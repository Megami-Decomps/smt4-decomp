"""Run a function's retail and rebuilt machine code side by side and compare what they do.

    python -B tools/behave.py <game> <function> [--runs N] [--seed N]

For a function that is not IDENTICAL yet, tools/fdiff.py only says that the code differs, not whether it still does the
same thing. This tool loads both objects (`orig/target` and `build/obj`) into an ARM emulator, gives each the same random
starting memory, and compares the calls made (order and arguments), the memory left behind and the returned value.

What the function works on is described by a scenario, `tests/behaviour/<game>/<function>.py`:

    ARGS = 3                      # integer arguments that `setup` returns
    RETURNS = False               # compare r0 at the end
    CALLS = {'randRange': 1}      # every function it calls, and how many of its arguments to compare
    DATA = {'g_table': 0x40,      # globals it uses, and their sizes (random bytes unless setup fills them);
            'DAT_x': ('g_table', 8)}  # or, for a symbol inside another global, that global and the offset
    def setup(m, rng):            # fill memory (m.alloc, m.w8/w16/w32), return the arguments
    def call(m, name, args):      # what a called function returns (and writes); 0 if not defined

Floats travel in their own registers: `setup` returns them as Python floats among the integers, a call that takes some
is listed as (integers, floats) with the floats last in `args`, `call` returns a float for a function that does, and
`RETURNS = 'float'` compares s0. Scenarios of one game can share code in a module beside them.

`call` may return `m.STOP` to end the run there, for a state the game itself cannot survive (what happened up to then is
still compared). A called function must only change r0, as the callees retail knows the register use of do. A pass means that no
difference showed up in the states the scenario makes, so make it reach every branch: the tool prints how much of the
retail code ran, and fails on less than all of it unless the scenario sets `COVERAGE` (a fraction) with the reason.

Needs `pip install unicorn pyelftools`; nothing in the build depends on it. Build the object first (tools/fdiff.py does).
"""

import argparse
import importlib.util
import json
import random
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CODE, STUBS, HEAP, STACK = 0x100000, 0x800000, 0x10000000, 0x20000000
CODE_SIZE, HEAP_SIZE, STACK_SIZE = 0x400000, 0x200000, 0x40000
RETURN = STUBS + 0xF000
STEP_LIMIT = 2_000_000
STOP = object()
COPIES = ('__aeabi_memcpy', '__aeabi_memcpy4', '__aeabi_memcpy8')
FIXED_COPY = '__ARM_common_memcpy4_'    # followed by the number of bytes
DIVISIONS = ('__aeabi_idiv', '__aeabi_idivmod', '__aeabi_uidiv', '__aeabi_uidivmod')


class Machine:
    """One object of the function, loaded with its relocations applied."""

    STOP = STOP

    def __init__(self, path, function, scenario, link_address=0):
        from elftools.elf.elffile import ELFFile
        import unicorn
        from unicorn import arm_const as arm
        self.arm, self.scenario = arm, scenario
        self.uc = uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        uc.ctl_set_cpu_model(arm.UC_CPU_ARM_1176)
        uc.mem_map(CODE, CODE_SIZE)
        uc.mem_map(STUBS, 0x10000)
        uc.mem_map(HEAP, HEAP_SIZE)
        uc.mem_map(STACK, STACK_SIZE)
        uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF << 20)
        uc.reg_write(arm.UC_ARM_REG_FPEXC, 1 << 30)
        self.names, self.log, self.ran = {}, [], set()
        self.data = {}
        self.heap = HEAP
        for name, size in getattr(scenario, 'DATA', {}).items():
            self.data[name] = self.data[size[0]] + size[1] if isinstance(size, tuple) else self.alloc(size)
        self.fixed = self.heap
        with open(path, 'rb') as handle:
            self._load(ELFFile(handle), function)
        self._move_tables(link_address)
        uc.hook_add(unicorn.UC_HOOK_CODE, self._stub, begin=STUBS, end=STUBS + 0xEFFF)
        uc.hook_add(unicorn.UC_HOOK_CODE, lambda _, pc, size, __: self.ran.add(pc), begin=CODE,
                    end=CODE + CODE_SIZE - 1)

    def _load(self, elf, function):
        base, at = {}, CODE
        for index, section in enumerate(elf.iter_sections()):
            if section['sh_flags'] & 2 and section['sh_size'] and section['sh_type'] != 'SHT_ARM_EXIDX':
                base[index] = at
                self.uc.mem_write(at, section.data() if section['sh_type'] != 'SHT_NOBITS'
                                  else bytes(section['sh_size']))
                at += (section['sh_size'] + 0xFF) & ~0xFF
        table = elf.get_section_by_name('.symtab')
        address = {}
        for index, symbol in enumerate(table.iter_symbols()):
            where = symbol['st_shndx']
            if where in base:
                address[index] = base[where] + symbol['st_value']
            elif where == 'SHN_UNDEF' and symbol.name:
                if symbol.name in self.data:
                    address[index] = self.data[symbol.name]
                else:
                    address[index] = STUBS + 4 * len(self.names)
                    self.names[address[index]] = symbol.name
            if symbol.name == function and where in base:
                self.entry, self.size = address[index], symbol['st_size']
                section = where
        self.literals = set()
        markers = sorted((s['st_value'], s.name[:2]) for s in table.iter_symbols()
                         if s['st_shndx'] == section and s.name[:2] in ('$a', '$d'))
        for (start, kind), (end, _) in zip(markers, markers[1:] + [(self.size, '')]):
            if kind == '$d':
                self.literals.update(range(base[section] + start, base[section] + end, 4))
        for relocations in elf.iter_sections():
            if relocations['sh_type'] not in ('SHT_REL', 'SHT_RELA') or relocations['sh_info'] not in base:
                continue
            for entry in relocations.iter_relocations():
                place = base[relocations['sh_info']] + entry['r_offset']
                target, kind = address.get(entry['r_info_sym'], 0), entry['r_info_type']
                word = self.r32(place)
                if kind in (1, 28, 29):
                    self.w32(place, (word & 0xFF000000) | (((target - place - 8) >> 2) & 0xFFFFFF))
                elif kind == 2:
                    self.w32(place, target + word)
                elif kind == 3:
                    self.w32(place, target + word - place)
                else:
                    raise SystemExit(f'relocation type {kind} is not supported')

    def _move_tables(self, link_address):
        """Moves the switch tables (`ldrcc pc, [pc, rN, lsl #2]`) that the split left with the addresses of the game
        itself instead of relocations."""
        for at in range(self.entry, self.entry + self.size, 4):
            if self.r32(at) & 0xFFFFFFF0 == 0x379FF100 and at not in self.literals:
                place = at + 8
                while link_address <= self.r32(place) < link_address + self.size and link_address:
                    self.w32(place, self.r32(place) - link_address + self.entry)
                    self.literals.add(place)
                    place += 4

    def alloc(self, size):
        at, self.heap = self.heap, (self.heap + size + 0x1F) & ~0x1F
        return at

    def write(self, at, data): self.uc.mem_write(at, bytes(data))
    def read(self, at, size): return bytes(self.uc.mem_read(at, size))
    def w8(self, at, value): self.write(at, (value & 0xFF).to_bytes(1, 'little'))
    def w16(self, at, value): self.write(at, (value & 0xFFFF).to_bytes(2, 'little'))
    def w32(self, at, value): self.write(at, (value & 0xFFFFFFFF).to_bytes(4, 'little'))
    def r32(self, at): return int.from_bytes(self.read(at, 4), 'little')

    def _args(self, count):
        arm = self.arm
        regs = [arm.UC_ARM_REG_R0, arm.UC_ARM_REG_R1, arm.UC_ARM_REG_R2, arm.UC_ARM_REG_R3]
        stack = self.uc.reg_read(arm.UC_ARM_REG_SP)
        if isinstance(count, tuple):    # (integer arguments, float arguments)
            return self._args(count[0]) + [self.f32(i) for i in range(count[1])]
        return [self.uc.reg_read(regs[i]) if i < 4 else self.r32(stack + 4 * (i - 4)) for i in range(count)]

    def f32(self, index):
        """The value of the float register s<index>."""
        return struct.unpack('<f', struct.pack('<I', self.uc.reg_read(self.arm.UC_ARM_REG_S0 + index)))[0]

    def set_f32(self, index, value):
        self.uc.reg_write(self.arm.UC_ARM_REG_S0 + index, struct.unpack('<I', struct.pack('<f', value))[0])

    def _divide(self, name):
        left, right = self._args(2)
        if 'uidiv' not in name:
            left, right = (value - (value >> 31 << 32) for value in (left, right))
        quotient = abs(left) // abs(right) if right else 0
        if (left < 0) != (right < 0):
            quotient = -quotient
        self.uc.reg_write(self.arm.UC_ARM_REG_R0, quotient & 0xFFFFFFFF)
        self.uc.reg_write(self.arm.UC_ARM_REG_R1, (left - quotient * right) & 0xFFFFFFFF)

    def _stub(self, uc, pc, size, _):
        arm, name = self.arm, self.names[pc]
        calls = self.scenario.CALLS
        if name in DIVISIONS:       # the compiler's own helpers, not calls of the source
            self._divide(name)
            uc.reg_write(arm.UC_ARM_REG_PC, uc.reg_read(arm.UC_ARM_REG_LR))
            return
        if name in COPIES or name.startswith(FIXED_COPY):
            to, source, count = self._args(3)
            self.write(to, self.read(source, count if name in COPIES else int(name[len(FIXED_COPY):])))
            uc.reg_write(arm.UC_ARM_REG_PC, uc.reg_read(arm.UC_ARM_REG_LR))
            return
        if name not in calls:
            raise KeyError(f'the scenario does not list the call to {name}')
        args = self._args(calls[name])
        self.log.append((name, tuple('stack' if STACK <= a < STACK + STACK_SIZE else a for a in args)))
        result = self.scenario.call(self, name, args) if hasattr(self.scenario, 'call') else 0
        if result is STOP:
            self.stopped = True
            uc.emu_stop()
            return
        if isinstance(result, float):
            self.set_f32(0, result)
        else:
            uc.reg_write(arm.UC_ARM_REG_R0, (result or 0) & 0xFFFFFFFF)
        uc.reg_write(arm.UC_ARM_REG_PC, uc.reg_read(arm.UC_ARM_REG_LR))

    def run(self, seed):
        """One run from the state `seed` gives; everything the comparison looks at."""
        arm, rng = self.arm, random.Random(seed)
        self.log, self.heap, self.rng = [], self.fixed, random.Random(seed ^ 0x5A5A5A)
        self.write(HEAP, bytes(HEAP_SIZE))
        self.write(STACK, b'\xCD' * STACK_SIZE)
        for name, at in self.data.items():
            if not isinstance(self.scenario.DATA[name], tuple):
                self.write(at, rng.randbytes(self.scenario.DATA[name]))
        args = self.scenario.setup(self, rng)
        for i, value in enumerate(a for a in args if isinstance(a, float)):
            self.set_f32(i, value)
        args = [a for a in args if not isinstance(a, float)]
        stack = STACK + STACK_SIZE - 0x100
        for i, value in enumerate(args):
            if i < 4:
                self.uc.reg_write([arm.UC_ARM_REG_R0, arm.UC_ARM_REG_R1, arm.UC_ARM_REG_R2, arm.UC_ARM_REG_R3][i],
                                  value & 0xFFFFFFFF)
            else:
                self.w32(stack + 4 * (i - 4), value)
        self.uc.reg_write(arm.UC_ARM_REG_SP, stack)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN)
        error, self.stopped = None, False
        try:
            self.uc.emu_start(self.entry, RETURN, count=STEP_LIMIT)
            if self.uc.reg_read(arm.UC_ARM_REG_PC) != RETURN and not self.stopped:
                error = 'did not return'
        except Exception as problem:
            if isinstance(problem, KeyError):
                raise SystemExit(problem.args[0])
            error = str(problem)
        returns = getattr(self.scenario, 'RETURNS', False)
        result = (self.f32(0) if returns == 'float' else self.uc.reg_read(arm.UC_ARM_REG_R0)) if returns else None
        return {'error': error, 'calls': self.log, 'result': result, 'memory': self.read(HEAP, HEAP_SIZE)}

    def missed(self):
        """The addresses of the function's code that never ran."""
        return [at - self.entry for at in range(self.entry, self.entry + self.size, 4)
                if at not in self.ran and at not in self.literals and self.r32(at) != 0xE320F000]


def describe(retail, built):
    for key in ('error', 'result'):
        if retail[key] != built[key]:
            return f'{key}: retail {retail[key]}, built {built[key]}'
    for i in range(max(len(retail['calls']), len(built['calls']))):
        pair = [run['calls'][i] if i < len(run['calls']) else None for run in (retail, built)]
        if pair[0] != pair[1]:
            return f'call {i}: retail {pair[0]}, built {pair[1]}'
    if retail['memory'] != built['memory']:
        at = next(i for i, (a, b) in enumerate(zip(retail['memory'], built['memory'])) if a != b)
        return f"memory at {HEAP + at:#x}: retail {retail['memory'][at]:#x}, built {built['memory'][at]:#x}"
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('game')
    parser.add_argument('function')
    parser.add_argument('--runs', type=int, default=2000)
    parser.add_argument('--seed', type=int, default=1)
    options = parser.parse_args()
    path = ROOT / 'tests' / 'behaviour' / options.game / f'{options.function}.py'
    sys.path.insert(0, str(path.parent))    # what the scenarios of a game share
    spec = importlib.util.spec_from_file_location('scenario', path)
    scenario = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(scenario)
    units = json.loads((ROOT / options.game / 'config/project.json').read_text())['units']
    unit = next(u for u in units if u['function'] == options.function)
    machines = [Machine(ROOT / options.game / unit[key], options.function, scenario, int(unit['address'], 0))
                for key in ('target', 'object')]
    faults = 0
    for seed in range(options.seed, options.seed + options.runs):
        retail, built = (machine.run(seed) for machine in machines)
        faults += retail['error'] is not None
        difference = describe(retail, built)
        if difference:
            print(f'DIFFERENT: {options.game} {options.function}, seed {seed}: {difference}')
            return 1
    missed = machines[0].missed()
    total = machines[0].size // 4 - len(machines[0].literals)
    coverage = 1 - len(missed) / total
    print(f'SAME: {options.game} {options.function}, {options.runs} runs, {coverage:.1%} of the retail code ran'
          + (f', {faults} runs faulted alike in both' if faults else ''))
    if coverage < getattr(scenario, 'COVERAGE', 1):
        print('not reached:', ' '.join(f'{at:#x}' for at in missed[:40]))
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
