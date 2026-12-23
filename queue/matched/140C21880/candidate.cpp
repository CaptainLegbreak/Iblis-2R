#include "D2R/Allocator.h"
extern const char g_000000014178D8B0[];   // 0x000000014178D8B0
struct Array_140C263E0;
void sub_0000000140C263E0(Array_140C263E0* pArray);   // 0x0000000140C263E0
struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pMember);   // 0x000000014008DC40

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C21880
void* sub_0000000140C21880(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014178D8B0;
    sub_0000000140C263E0((Array_140C263E0*)(reinterpret_cast<char*>(pObject) + 0x40));
    sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(reinterpret_cast<char*>(pObject) + 0x18));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
