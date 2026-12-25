/* Content copy constructor: creates the content's body object over the source content's model (MoriModelContent.cpp line 239). */
#include "Model/MoriModelBody.h"

extern "C" {

void moriModelContentCopyBody(MoriModelContent *content, MoriModelContent *source, Obj557b18 *parent)
{
    content->body = moriModelBodyCreate(source->resource, parent);
}

} /* extern "C" */
