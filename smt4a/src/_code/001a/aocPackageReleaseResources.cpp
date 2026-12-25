/* NON_MATCHING: retail spills the linked resource to the stack and keeps the completion offset in fp;
 * here it is the other way round. */
#include "addon/AocPackage.h"
#include "gamedata/DataTable.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "gamedata/DataTableAccess_VariantA.h"
#include "shard/W6_W6Match2_TextureHolder.h"

/* One block of a model's block list. */
struct AocResourceBlock {
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ void *data;
    /* 0x10 */ AocResourceBlock *next;
};

struct AocResourceBlockList {
    /* 0x00 */ void *buffer;
    /* 0x04 */ AocResourceBlock *first;
};

struct AocResourceTexture {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ AsdTexture *texture;
};

struct AocResourceImage {
    /* 0x00 */ AocResourceTexture *texture;
};

/* The runtime data built from a kind 0x15, 0x17, 0x1A or 0x3B file. */
struct AocLinkedResource {
    /* 0x00 */ AocResourceImage *image;
    /* 0x04 */ AocResourceBlockList *blocks;
};

extern "C" {
/* Frees what the package's loaded files built; the kinds that stay loaded are freed only when
 * `releaseAll` is set. */
void aocPackageReleaseResources(AocPackage *package, s32 releaseAll)
{
    if (package->directoryFile == NULL || package->files == NULL || !package->directoryLoaded) {
        return;
    }
    AocPackageDirectoryEntry *entries =
        (AocPackageDirectoryEntry *)dataTableGetEntries(
            dataTableFileGetTable(reinterpret_cast<u32>(package->directoryFile), 0));
    if (entries == NULL || !package->directoryLoaded || package->directoryFile == NULL) {
        return;
    }
    u32 count = dataTableGetCount(dataTableFileGetTable(reinterpret_cast<u32>(package->directoryFile), 0));
    for (u32 i = 0; i < count; i++) {
        /* some kinds stay loaded until the whole package goes */
        bool release = false;
        if (releaseAll != 0) {
            release = true;
        } else {
            switch (entries[i].kind) {
            case 3:
            case 5:
            case 6:
            case 11:
            case 19:
            case 21:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
            case 40:
            case 41:
            case 42:
            case 45:
            case 46:
            case 47:
            case 59:
                break;
            default:
                release = true;
                break;
            }
        }
        if (!release) {
            continue;
        }
        if (!package->files[i].available || !package->files[i].completion) {
            continue;
        }
        if (entries[i].kind == 21 || entries[i].kind == 23 || entries[i].kind == 26 || entries[i].kind == 59) {
            AocLinkedResource *resource = (AocLinkedResource *)package->files[i].linkedResource;
            if (resource != NULL) {
                if (resource->blocks != NULL) {
                    AocResourceBlock *block = resource->blocks->first;
                    while (block != NULL) {
                        AocResourceBlock *next = block->next;
                        asdMemFree(block->data);
                        asdMemFree(block);
                        block = next;
                    }
                    asdMemFree(resource->blocks->buffer);
                    asdMemFree(resource->blocks);
                    resource->blocks = NULL;
                }
                if (entries[i].kind == 26 && resource->image->texture != NULL) {
                    asdTextureRelease(resource->image->texture->texture);
                }
                AocResourceImage *image = resource->image;
                if (image->texture != NULL) {
                    asdMemFree(image->texture);
                    image->texture = NULL;
                }
                asdMemFree(resource->image);
                if (package->files[i].linkedResource != NULL) {
                    asdMemFree(package->files[i].linkedResource);
                    package->files[i].linkedResource = NULL;
                }
            }
        } else if (package->files[i].linkedResource != NULL) {
            asdMemFree(package->files[i].linkedResource);
            package->files[i].linkedResource = NULL;
        }
        if (package->files[i].data != NULL) {
            asdMemFree(package->files[i].data);
            package->files[i].data = NULL;
        }
        package->files[i].available = 0;
        package->files[i].completion = 0;
    }
}

} /* extern "C" */
