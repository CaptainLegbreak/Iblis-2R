#include "D2R/Allocator.h"
extern const char g_00000001416A03B0[];   // 0x00000001416A03B0
struct Array_14005E9D0;
void sub_000000014005E9D0(Array_14005E9D0* pArray);   // 0x000000014005E9D0
struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pMember);   // 0x000000014007E4D0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140BA6BB0
void* sub_0000000140BA6BB0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416A03B0;
    sub_000000014005E9D0((Array_14005E9D0*)(reinterpret_cast<char*>(pObject) + 0x40));
    sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(reinterpret_cast<char*>(pObject) + 0x18));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
