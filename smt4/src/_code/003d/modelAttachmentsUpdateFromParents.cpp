/* NON_MATCHING: 26 lines: block layout and the translation add (nw::math::VEC3Add) match; only the state pointer's
 * register differs (retail r5, the parent entry r4; ours r4/r5). */
#include "common.h"
#include "nw/math/VEC3.h"

struct AttachedModel {
    u8 unk00[8];
    u32 model; /* 0x08 */
};
/* The attachment's offset and the parent's anchor translation are nw::math vectors (added with VEC3Add). */
typedef nw::math::VEC3 AttachmentOffset;
struct ModelAttachment {
    AttachedModel *object; /* 0x00 */
    s32 parentId;         /* 0x04 */
    u32 unk08;
    f32 blend;            /* 0x0c */
    AttachmentOffset offset; /* 0x10 */
    u8 unk1c[8];
    u32 flags;            /* 0x24 */
};
struct ModelParent {
    s32 id;
    u32 unk04;
    u8 transform[0x24]; /* 0x08 */
    u32 flags;         /* 0x2c */
};
struct AttachedModelState {
    u8 unk000[0x190];
    ModelAttachment attachments[50]; /* 0x190 */
    u8 unk960[0xa38];
    ModelParent parents[50]; /* 0x1398 */
};
struct ModelPose {
    u8 data[0x208];
};
struct ModelPosition {
    f32 x, y, z;
};

extern "C" {
void effectComputeScaledImageBounds(void *transform, ModelPosition *position, f32 blend);
void enemyDrawComputeSpriteAnchorOffset(void *transform, AttachmentOffset *translation, f32 blend);
void modelSetPosition(u32 model, s32 node, const ModelPosition *position);
void nodeSetTranslation(u32 model, s32 node, const AttachmentOffset *translation);
void FUN_003108b0(ModelPose *pose, AttachedModel *object);
void FUN_0032360c(AttachedModel *object, void *transform, ModelPose *pose);

// Resolve each enabled attachment against a live parent and copy its model transform.
u32 modelAttachmentsUpdateFromParents(AttachedModelState *state)
{
    ModelPose pose;
    AttachmentOffset translation;
    ModelPosition position;
    for (s32 index = 0; index < 50; ++index) {
        ModelAttachment *attachment = &state->attachments[index];
        if ((attachment->flags & 2) != 0) {
            bool found = false;
            for (s32 live = 0; live < 50; ++live) {
                if (state->parents[live].id == attachment->parentId && (state->parents[live].flags & 1) != 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return 0;
            }
            for (s32 parent = 0; parent < 50; ++parent) {
                ModelParent *source = &state->parents[parent];
                if (source->id == attachment->parentId) {
                    effectComputeScaledImageBounds(source->transform, &position, attachment->blend);
                    modelSetPosition(attachment->object->model, 0, &position);
                    enemyDrawComputeSpriteAnchorOffset(source->transform, &translation, attachment->blend);
                    nw::math::VEC3Add(&translation, &translation, &attachment->offset);
                    nodeSetTranslation(attachment->object->model, 0, &translation);
                    FUN_003108b0(&pose, attachment->object);
                    FUN_0032360c(attachment->object, source->transform, &pose);
                    break;
                }
            }
        }
    }
    return 1;
}
}
