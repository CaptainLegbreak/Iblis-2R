#include "D2R/Allocator.h"
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pObject);   // 0x0000000140855A40

struct Owner_00000001409A2FA0
{
    Object_00000001409A2FA0* pObject;       // 0x00
};

// Releases the owned object: clears the pointer, destroys the object and frees it.
// 0x00000001409A2FA0
Owner_00000001409A2FA0* sub_00000001409A2FA0(Owner_00000001409A2FA0* pThis)
{
    Object_00000001409A2FA0* pObject = pThis->pObject;
    pThis->pObject = nullptr;
    if (pObject)
    {
        sub_0000000140855A40(pObject);
        GetAllocator()->Free(pObject);
    }
    return pThis;
}
