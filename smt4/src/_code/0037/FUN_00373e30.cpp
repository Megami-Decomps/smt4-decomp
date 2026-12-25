/* NON_MATCHING: the material loop, the array reset and the allocator release match; as in the twin
 * (smt4a Obj55bc7c's destructor) retail guards the emptied element-destroy loop with an unsigned pointer
 * compare and counts it from 1, armcc counts from 0 against the signed size. */
#include "classes/Obj55bc7c.h"

extern "C" {

void nw_gfx_Material_DestroyResMaterial(u32 owner, u32 material);
extern u32 _ZTV9Obj421860[];

/* The smt4 twin of smt4a's Obj55bc7c (classes/Obj55bc7c.h). */
struct Obj421860 {
    /* 0x00 */ const void *vtable;
    /* 0x04 */ u32 owner;
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ MaterialArray<MaterialHandle> materials;
};

/* The destructor: destroys every material resource of the array, then releases the array. */
Obj421860 *FUN_00373e30(Obj421860 *self)
{
    self->vtable = &_ZTV9Obj421860[2];
    u32 owner = self->owner;
    MaterialHandle *end = self->materials.end;
    for (MaterialHandle *material = self->materials.begin; material != end; ++material) {
        nw_gfx_Material_DestroyResMaterial(owner, material->value);
    }
    self->materials.~MaterialArray();
    return self;
}

} /* extern "C" */
