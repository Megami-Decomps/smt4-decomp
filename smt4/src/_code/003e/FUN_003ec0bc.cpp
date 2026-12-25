/* NON_MATCHING: retail loads and stores the heap's vtable pointer last, after the lock's count (this build right
 * after the third base word); both classes' vtables and destructors go by other names in the image's symbols
 * (_ZTV9Obj420f28, expHeapDestroyB, _ZTV9Obj420eec+0x2c, FUN_0035ac34). */
#include "nn/fnd/ExpHeapBase.h"
#include "nn/os/CriticalSection.h"

/* The expanding heap with a lock (vtable at 0x420f28): Obj420eec's layout, then the lock, initialised later. */
class LockedExpHeap : public nn::fnd::ExpHeapBase {
public:
    LockedExpHeap() : unk54(0), lock(nn::os::CRITICAL_SECTION_DEFERRED) {}
    virtual ~LockedExpHeap();

    /* 0x54 */ u32 unk54;
    /* 0x58 */ nn::os::CriticalSection lock;
};
typedef char LockedExpHeapSizeCheck[sizeof(LockedExpHeap) == 0x64 ? 1 : -1];

/* The allocator interface on a heap that is set later (vtable at 0x420f18). */
class HeapAllocator {
public:
    HeapAllocator() : heap(NULL) {}
    virtual void *allocate(u32 bytes, s32 alignment);
    virtual void release(void *block);
    ~HeapAllocator();

    /* 0x04 */ nn::fnd::ExpHeapBase *heap;
};

extern "C" {

/* The file's static initialiser constructs these. */
LockedExpHeap DAT_004eab5c;
HeapAllocator DAT_004eabc0;

} /* extern "C" */
