#include "D2R/Allocator.h"
struct sub_0000000140C217C0_Object
{
    char aUnk00[0x38];
    bool bActive;                           // 0x38
};

// 0x0000000140C217C0
sub_0000000140C217C0_Object* sub_0000000140C217C0(sub_0000000140C217C0_Object* pObject, unsigned int nFlags)
{
    pObject->bActive = false;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
