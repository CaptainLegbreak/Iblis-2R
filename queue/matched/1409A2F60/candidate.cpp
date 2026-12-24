#include "D2R/Allocator.h"
struct D2Object1409A4240Strc;
void sub_00000001409A4240(D2Object1409A4240Strc* pObject);   // 0x00000001409A4240
void sub_00000001409A4910(char* pThis);   // 0x00000001409A4910
extern const char g_0000000141675DA0[];   // 0x0000000141675DA0
extern const char g_0000000141675DD0[];   // 0x0000000141675DD0
extern const char g_000000014164FF38[];   // 0x000000014164FF38

struct Object_1409A2F60
{
    const void* pVtbl;          // 0x00
    const void* pMemberVtbl;    // 0x08
};

// Scalar deleting destructor (compiler-made in the original): sets this class's vtables, destroys the member at +0x08,
// resets to the base vtable, then frees the object when asked to.
// 0x00000001409A2F60
Object_1409A2F60* sub_00000001409A2F60(Object_1409A2F60* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141675DA0;
    pObject->pMemberVtbl = g_0000000141675DD0;
    sub_00000001409A4910(reinterpret_cast<char*>(&pObject->pMemberVtbl));
    sub_00000001409A4240(reinterpret_cast<D2Object1409A4240Strc*>(&pObject->pMemberVtbl));
    pObject->pVtbl = g_000000014164FF38;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
