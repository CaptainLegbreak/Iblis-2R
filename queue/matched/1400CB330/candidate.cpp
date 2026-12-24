// 0x00000001400CB330  calls 0x1400C6EF0 for each entry of a list held at +0x440 of the object at +0x78

#include "D2Assert.h"

struct Overlay
{
    char _unk0x00[0xB0];
    Overlay* pNext;   // 0xB0
};

struct sub_00000001400CB330_Owner
{
    char _unk0x00[0x440];
    Overlay* pFirst;  // 0x440
};

struct Unit
{
    char _unk0x00[0x78];
    sub_00000001400CB330_Owner* pOwner; // 0x78
};

void sub_00000001400C6EF0(Unit*u,Overlay*wanted);   // 0x00000001400C6EF0

// 0x00000001400CB330
void sub_00000001400CB330(Unit* pObject)
{
    D2_ASSERT(pObject && pObject->pOwner);

    Overlay* pNext;
    for (Overlay* pNode = pObject->pOwner->pFirst; pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        sub_00000001400C6EF0(pObject, pNode);
    }
}
