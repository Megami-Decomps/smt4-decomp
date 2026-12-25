/* NON_MATCHING: 12 lines. The instance storage multiplies as retail does (late-inlined helper, like smt4a's
 * FUN_0015fea8); retail forms the player table size through r0 (here r1), computes the buffer's aligned size before
 * the header's in the peeled iteration, and adds the aligned buffer size first. */
#include "gfx/ModelMemoryRequirements.h"
extern "C" {
u32 FUN_00141ff8(u32 resource);
s32 FUN_00142014(u32 resource, u32 id, ModelBufferRequirements *requirements);
s32 nw_snd_SoundArchive_ReadSoundArchivePlayerInfo(u32 resource, ModelObjectRequirements *requirements);

static __inline u32 modelAlignedStorage(u32 bytes)
{
    return (bytes + 3) & ~3u;
}

/* Storage for `count` sound instances of `size` bytes (nw::snd's SoundInstanceManager<T>::GetRequiredMemSize, which
 * retail inlines late: its products stay plain multiplies where the in-place track storage is strength-reduced). */
static u32 instanceStorage(s32 count, u32 size)
{
    return size * count;
}

/* Include each buffer's aligned allocator header and all model-related object storage. */
s32 FUN_0012201c(u32 unused, u32 resource)
{
    u32 count = FUN_00141ff8(resource);
    u32 bytes = modelAlignedStorage(count * 0x48);
    u32 index = 0;
    while (index < count) {
        ModelBufferRequirements buffers;
        if (FUN_00142014(resource, index | 0x04000000, &buffers) && buffers.bytes && buffers.count > 0) {
            for (s32 buffer = 0; buffer < buffers.count; ++buffer)
                bytes = ((bytes + 0x3F) & ~0x1Fu) + modelAlignedStorage(buffers.bytes);
        }
        ++index;
    }
    ModelObjectRequirements objects;
    if (nw_snd_SoundArchive_ReadSoundArchivePlayerInfo(resource, &objects)) {
        bytes += modelAlignedStorage(instanceStorage(objects.modelCount, 0x558));
        bytes += modelAlignedStorage(instanceStorage(objects.materialCount, 0x460));
        bytes += modelAlignedStorage(instanceStorage(objects.animationCount, 0x2BD4));
        bytes += modelAlignedStorage(objects.instanceCount * 0xCC);
    }
    return bytes;
}
}
