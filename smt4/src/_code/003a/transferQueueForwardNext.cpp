/* NON_MATCHING: 40 lines: the build loads the ring's capacity and begin before building the advanced cursor (saving
 * r6 as well, a 32-byte frame), where retail loads them after the address is formed. */
#include "shard/CircularTransferQueue.h"
#include "util/ByteRing.h"

struct BufferedPacketPending {
    TransferDescriptor *items;
    u32 unk04;
    u32 capacity;
    u32 readIndex;
    u32 tailIndex;
    u32 count;
};
struct BufferedPacketInput {
    u32 unk00;
    ByteRing bytes; // 0x04
    TransferDescriptorRing accepted; // 0x20
    BufferedPacketPending pending; // 0x34
};
typedef char BufferedPacketInputLayoutCheck[offsetof(BufferedPacketInput, accepted) == 0x20 &&
    offsetof(BufferedPacketInput, pending.items) == 0x34 &&
    offsetof(BufferedPacketInput, pending.readIndex) == 0x40 &&
    offsetof(BufferedPacketInput, pending.count) == 0x48 ? 1 : -1];

/* A cursor at the oldest byte in the ring; the address is NULL when the ring is empty. */
static __inline ByteRingCursor bufferedPacketBegin(ByteRing *ring)
{
    u32 position = ring->readOffset;
    u8 *address = ring->occupied != 0 ? ring->begin + position : NULL;
    return ByteRingCursor(ring, address, position);
}

/* The cursor `amount` bytes further on, the address wrapped into the ring. */
static __inline ByteRingCursor bufferedPacketAdvance(ByteRingCursor cursor, u32 amount)
{
    u8 *address = cursor.address + amount;
    if (cursor.ring->begin + cursor.ring->capacity <= address)
        address -= cursor.ring->capacity;
    return ByteRingCursor(cursor.ring, address, cursor.position + amount);
}

extern "C" {
u32 FUN_003fbc38(TransferDescriptorRing *descriptors, const TransferDescriptor *packet);
ByteRingCursor FUN_003fb848(ByteRing *buffer, ByteRingCursor first, ByteRingCursor last);

// Forward one pending packet and discard the corresponding byte range only after acceptance.
u32 transferQueueForwardNext(BufferedPacketInput *input)
{
    if (input->pending.count == 0)
        return 0;
    if (FUN_003fbc38(&input->accepted, &input->pending.items[input->pending.readIndex]) == 0)
        return 0;
    const TransferDescriptor &accepted = input->accepted.items[input->accepted.pending - 1];
    ByteRingCursor end = bufferedPacketAdvance(bufferedPacketBegin(&input->bytes), accepted.payload->size);
    FUN_003fb848(&input->bytes, bufferedPacketBegin(&input->bytes), end);
    if (--input->pending.count == 0) {
        input->pending.tailIndex = 0;
        input->pending.readIndex = 0;
    } else {
        input->pending.readIndex++;
        if (input->pending.readIndex == input->pending.capacity)
            input->pending.readIndex = 0;
    }
    return 1;
}
}
