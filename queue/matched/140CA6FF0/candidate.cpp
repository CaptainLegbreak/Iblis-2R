#include "D2R/Allocator.h"
struct Owner_140D16770;
void sub_0000000140D16770(Owner_140D16770* pThis);   // 0x0000000140D16770
struct Object_140CA6CF0;
void sub_0000000140CA6CF0(Object_140CA6CF0* pThis);   // 0x0000000140CA6CF0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140CA6FF0
void* sub_0000000140CA6FF0(void* pObject, unsigned int nFlags)
{
    sub_0000000140D16770((Owner_140D16770*)(reinterpret_cast<char*>(pObject) + 0x50));
    sub_0000000140CA6CF0((Object_140CA6CF0*)pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
