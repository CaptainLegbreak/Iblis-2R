#include "D2R/Allocator.h"
struct Object_1409C5D00;
void sub_00000001409C5D00(Object_1409C5D00* pThis);   // 0x00000001409C5D00
void sub_00000001409C0750(Object_1409C5D00* pNode);   // 0x00000001409C0750
extern const char g_0000000141679510[];   // 0x0000000141679510
extern const char g_0000000141678D78[];   // 0x0000000141678D78

struct Object_1409B95B0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x18];
    const void* pSecondVtbl;                // 0x20
};

// Scalar deleting destructor (compiler-made in the original): resets both vtables, runs the two destructor steps,
// then frees the object when asked to.
// 0x00000001409B95B0
Object_1409B95B0* sub_00000001409B95B0(Object_1409B95B0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141679510;
    pObject->pSecondVtbl = g_0000000141678D78;
    sub_00000001409C5D00(reinterpret_cast<Object_1409C5D00*>(pObject));
    sub_00000001409C0750(reinterpret_cast<Object_1409C5D00*>(pObject));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
