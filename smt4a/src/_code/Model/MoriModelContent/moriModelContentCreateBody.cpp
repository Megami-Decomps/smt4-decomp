/* Content constructor: creates the content's body object (MoriModelContent.cpp line 239). */
#include "Model/MoriModelBody.h"

extern "C" {
void moriModelContentCreateBody(MoriModelContent *content, Obj557b18 *parent)
{
    content->body = moriModelBodyCreate(content->resource, parent);
}

} /* extern "C" */
