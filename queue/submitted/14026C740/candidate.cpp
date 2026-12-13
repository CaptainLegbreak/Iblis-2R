// Asserts the object exists and is not of type 5, then refreshes it (0x14026AB30) when it has a target.
#include "D2Assert.h"

struct Object_000000014026C740
{
    int nType;            // 0x00
    char pad04[0x34];
    void* pTarget;        // 0x38
};

void sub_000000014026AB30(Object_000000014026C740* pObject, int nMode);   // 0x000000014026AB30

// 0x000000014026C740
void sub_000000014026C740(Object_000000014026C740* pObject)
{
    D2_ASSERT(pObject);
    D2_ASSERT(pObject->nType != 5);
    if (pObject->pTarget)
        sub_000000014026AB30(pObject, 1);
}
