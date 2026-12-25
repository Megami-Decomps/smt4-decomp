#include "shard/S1AsdTexTable.h"
#include "shard/W6_W6Match2_EntrySequence.h"
#include "addon/AocPackage.h"
#include "sys/FileQueueApi.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "gfx/StexLoad.h"
#include "util/BitsAndBytes.h"

extern "C" {

char *libc_strcat(char *destination, const char *source);
u32 libc_strlen(const char *text);
s32 rt_memcmp(const void *left, const void *right, u32 size);
StexHeader *aocTexExpandCompressedData(StexHeader *data, u32 mode, u32 alignment);
AsdTexture *asdTextureCreate(s32 shared);
extern FileQueue *g_aocDisplay;

/* Loads the STEX file of the entry's texture (a path under the table file's directory, ".cmp" or ".stex")
 * from the package at `packagePath`, and creates its texture unless the image is external. */
s32 aocTextureNodeLoad(const char *packagePath, TexTableNamedEntry *entry, AocPackageFile *file)
{
    char texturePath[128];
    char requestPath[128];
    u32 bytes;

    TexTableNode *node = entry->node;
    libc_strcpy(reinterpret_cast<unsigned int *>(texturePath), reinterpret_cast<unsigned int *>(entry->file->directory));
    if (node->name[0] == '-')
        libc_strcat(texturePath, entry->slots[-static_cast<s8>(node->name[1])].node->name);
    else
        libc_strcat(texturePath, node->name);
    if (entry->node->compressed)
        libc_strcat(texturePath, ".cmp");
    else
        libc_strcat(texturePath, ".stex");
    if (libc_strlen(node->name) == 0) {
        entry->texture = NULL;
    } else {
        libc_strcpy(reinterpret_cast<unsigned int *>(requestPath),
                    reinterpret_cast<unsigned int *>(const_cast<char *>(packagePath)));
        if ((entry->flags & ~TEXENTRY_RETRY) == 0) {
            u32 mode = 1;
            if (entry->flags & TEXENTRY_RETRY)
                mode = 3;
            u32 loadFlags = mode;
            if (entry->node->compressed) {
                if (loadFlags & 2)
                    loadFlags &= ~2;
                else
                    loadFlags |= 2;
            }
            StexHeader *data = reinterpret_cast<StexHeader *>(fileQueueRequestAndWait(
                g_aocDisplay, requestPath, texturePath, &bytes, loadFlags, 0x80, file));
            if (data != NULL) {
                if (entry->node->compressed)
                    data = aocTexExpandCompressedData(data, mode, 0x80);
                if (rt_memcmp(data, "STEX", 4) == 0) {
                    if (data->external == 0) {
                        s32 shared = 0;
                        if (entry->flags & TEXENTRY_RETRY)
                            shared = 1;
                        entry->texture = asdTextureCreate(shared);
                        entry->texture->target = data->target;
                        entry->texture->dimensions.width = data->width;
                        entry->texture->dimensions.height = data->height;
                        entry->texture->image.format = data->format;
                        entry->texture->image.type = data->type;
                        entry->texture->storage.bytes = bytes - data->dataOffset;
                        flagsSetBits(&entry->texture->storage.flags, 0x10);
                        if (data->version == 1) {
                            entry->texture->unk3c = 1;
                            entry->texture->unk40 = 1;
                        }
                        entry->texture->storage.pixels = reinterpret_cast<u8 *>(data) + data->dataOffset;
                    } else {
                        entry->texture = NULL;
                    }
                    entry->fileData = reinterpret_cast<u8 *>(data);
                    flagsSetBits(&entry->flags, 2);
                    return 1;
                }
                asdMemFree(data);
            }
        }
    }
    return 0;
}

} /* extern "C" */
