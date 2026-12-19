#include "D2R/Allocator.h"
extern const char g_000000014178D810[];   // 0x000000014178D810
struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pMember);   // 0x000000014008DC40

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C219F0
void* sub_0000000140C219F0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pObject) + 0x58) = 0;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014178D810;
    sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(reinterpret_cast<char*>(pObject) + 0x18));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
