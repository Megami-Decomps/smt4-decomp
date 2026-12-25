#include "Model/MoriModelBody.h"
#include "Model/MoriModelResource.h"

extern "C" {
/* Loads the content's model and creates its body (MoriModelContent.cpp line 239). */
void moriModelContentLoadBody(MoriModelContent *content, Obj557b18 *parent)
{
    if (content->file != NULL) {
        content->resource = moriModelResourceCreate(&MoriModelRequest().bindTarget(content->file)
            .setCommandHeap(content->requestFirst).setKeyHeap(content->requestSecond).setMode(content->requestMode));
        content->body = moriModelBodyCreate(content->resource, parent);
    }
}

} /* extern "C" */
