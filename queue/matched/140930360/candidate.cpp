#include "D2R/Allocator.h"
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pObject);   // 0x00000001407E4890

struct Owner_0000000140930360
{
    Object_0000000140930360* pObject;       // 0x00
};

// Releases the owned object: clears the pointer, destroys the object and frees it.
// 0x0000000140930360
Owner_0000000140930360* sub_0000000140930360(Owner_0000000140930360* pThis)
{
    Object_0000000140930360* pObject = pThis->pObject;
    pThis->pObject = nullptr;
    if (pObject)
    {
        sub_00000001407E4890(pObject);
        GetAllocator()->Free(pObject);
    }
    return pThis;
}
