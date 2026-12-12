#include "D2Assert.h"

struct sub_000000014036F610_Child
{
    unsigned char aUnknown00[0xC8];
    bool bDirty;
};

struct sub_000000014036F610_Object
{
    unsigned char aUnknown00[8];
    sub_000000014036F610_Child* pChild;
};

void sub_000000014036F380(sub_000000014036F610_Object* pObject);   // 0x000000014036F380

// 0x000000014036F610
void sub_000000014036F610(sub_000000014036F610_Object* pObject)
{
    sub_000000014036F380(pObject);
    D2_ASSERT(pObject->pChild);
    pObject->pChild->bDirty = true;
}
