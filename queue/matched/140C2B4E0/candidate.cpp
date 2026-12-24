#include "D2R/Allocator.h"
struct Owner_140C93D10;
void sub_0000000140C93D10(Owner_140C93D10* pThis);   // 0x0000000140C93D10
struct Object_140C2B1E0;
void sub_0000000140C2B1E0(Object_140C2B1E0* pThis);   // 0x0000000140C2B1E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C2B4E0
void* sub_0000000140C2B4E0(void* pObject, unsigned int nFlags)
{
    sub_0000000140C93D10((Owner_140C93D10*)(reinterpret_cast<char*>(pObject) + 0x50));
    sub_0000000140C2B1E0((Object_140C2B1E0*)pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
