/* Content constructor: creates the content's binding object (MoriModelContent.cpp line 251). */
#include "common.h"
#include <new>
#include "classes/Obj557b58.h"
#include "Model/MoriModelBody.h"

extern "C" {

void moriModelContentCreateBinding(MoriModelContent *content)
{
    /* The binding's constructor takes the resource as a word (its mangled name keeps `unsigned int`). */
    u32 resource = reinterpret_cast<u32>(content->resource);
    content->binding = new (g_moriModelContentSourcePath, 0xfb) Obj557b58(resource);
}

} /* extern "C" */
