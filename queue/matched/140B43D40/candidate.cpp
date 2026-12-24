#include "D2R/Allocator.h"
extern const char g_000000014169B988[];   // 0x000000014169B988
extern const char g_000000014169B908[];   // 0x000000014169B908
extern const char g_000000014169B958[];   // 0x000000014169B958

struct Object_140B43D40
{
    const void* pVtbl00;    // 0x00
    const void* pVtbl08;    // 0x08
    const void* pVtbl10;    // 0x10
};

// Scalar deleting destructor of a class with three interface bases: resets the vtables, then frees through the default allocator.
// 0x0000000140B43D40
Object_140B43D40* sub_0000000140B43D40(Object_140B43D40* pObject, unsigned int nFlags)
{
    pObject->pVtbl00 = g_000000014169B988;
    pObject->pVtbl08 = g_000000014169B908;
    pObject->pVtbl10 = g_000000014169B958;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
