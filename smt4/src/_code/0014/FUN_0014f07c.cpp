/* NON_MATCHING: 49 lines, as its twin smt4a FUN_001ad8c4: retail keeps the null result in r8 (a zero shared with the
 * empty path), loads the mask constant 2 before the skeleton flags and numbers the owner/target/options r5/r4/r7. */
#include "gfx/ModelBoneAnimation.h"
#include "AsdSDK/asdMemoryGetDefaultAllocator.h"
extern "C" {
s32 nw_anim_res_ResAnim_IsFullBakedAnim(void **resource);
void nw_gfx_SkeletalModel_SetFullBakedAnimEnabled(AsdMdlSceneNode *owner, s32 enabled);
ModelBoneAnimationInstance *FUN_00154080(ModelBoneAnimationCreateInfo *info, void *allocator);

// Build an animation for the model's active skeleton target, then bind it.
ModelBoneAnimationInstance *FUN_0014f07c(AsdMdlSceneNode *owner, void *resource, u32 options)
{
    ModelBoneAnimationTarget *target = owner->activeTarget;
    ModelBoneResource *modelResource = ModelBoneResource::cast(owner->boneResource);
    ModelBoneSkeleton *skeleton = modelResource->skeleton.get();
    if (nw_anim_res_ResAnim_IsFullBakedAnim(&resource))
        nw_gfx_SkeletalModel_SetFullBakedAnimEnabled(owner, 1);
    void *animationResource = resource;
    f32 duration = target->resource->duration;
    bool combinedTransforms = skeleton->hasFlags(2);
    ModelBoneAnimationInstance *instance = NULL;
    if (animationResource != NULL) {
        void *allocator = asdMemoryGetDefaultAllocator();
        ModelBoneAnimationCreateInfo info;
        info.resource = animationResource;
        info.duration = duration;
        info.options = options;
        info.enabled = 1;
        instance = FUN_00154080(&info, allocator);
        instance->separateTransforms = !combinedTransforms;
    }
    instance->vtbl->target.bind(instance, target);
    return instance;
}
}
