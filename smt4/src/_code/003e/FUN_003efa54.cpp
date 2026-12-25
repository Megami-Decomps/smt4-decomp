/* NON_MATCHING: 4 lines, two symbol names: the owner's destructor and the CRC table's constructor are FUN_003575a0
 * and FUN_003611e4 in the image's symbols. */
#include "common.h"

/* nn::os::TransferMemoryBlock: the shared block, its handle and whether it was allocated here. */
class TransferMemoryOwner {
public:
    TransferMemoryOwner() : unk00(0), unk04(0), unk08(0), unk0c(0), unk10(0), handle(0), unk18(0) {}
    ~TransferMemoryOwner();

    /* 0x00 */ u32 unk00;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 unk0c;
    /* 0x10 */ u8 unk10;
    /* 0x14 */ u32 handle;
    /* 0x18 */ u8 unk18;
};

/* The table of an 8-bit CRC (polynomial 7), filled by its constructor. */
class Crc8Table {
public:
    Crc8Table();
    /* 0x000 */ u8 unk00;
    /* 0x001 */ u8 values[0x100];
};

/* The byte every packet starts with. */
struct PacketMagic {
    explicit PacketMagic(u8 value) : value(value) {}
    u8 value;
};

struct PacketState {
    PacketState() : magic(0xa5) {}
    /* 0x00 */ u8 unk00[0x40];
    /* 0x40 */ PacketMagic magic;
    /* 0x41 */ u8 unk41[3];
    /* 0x44 */ Crc8Table crc;
};

extern "C" {

/* The file's static initialiser constructs these. */
TransferMemoryOwner DAT_004efb30;
PacketState DAT_004efb50;

} /* extern "C" */
