// Asserts the object exists and is not of type 5, then refreshes it (0x140223CB0) when it has a target.
#include "D2Assert.h"

struct Object_00000001402258C0
{
    int nType;            // 0x00
    char pad04[0x34];
    void* pTarget;        // 0x38
};

void sub_0000000140223CB0(Object_00000001402258C0* pObject, int nMode);   // 0x0000000140223CB0

// 0x00000001402258C0
void sub_00000001402258C0(Object_00000001402258C0* pObject)
{
    D2_ASSERT(pObject);
    D2_ASSERT(pObject->nType != 5);
    if (pObject->pTarget)
        sub_0000000140223CB0(pObject, 1);
}
