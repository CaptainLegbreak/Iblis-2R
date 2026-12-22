// 0x00000001400E29A0  calls 0x1400DE6F0 for each entry of a list held at +0x440 of the object at +0x78

#include "D2Assert.h"

struct Overlay
{
    char _unk0x00[0xB0];
    Overlay* pNext;   // 0xB0
};

struct sub_00000001400E29A0_Owner
{
    char _unk0x00[0x440];
    Overlay* pFirst;  // 0x440
};

struct Unit
{
    char _unk0x00[0x78];
    sub_00000001400E29A0_Owner* pOwner; // 0x78
};

void sub_00000001400DE6F0(Unit*u,Overlay*wanted);   // 0x00000001400DE6F0

// 0x00000001400E29A0
void sub_00000001400E29A0(Unit* pObject)
{
    D2_ASSERT(pObject && pObject->pOwner);

    Overlay* pNext;
    for (Overlay* pNode = pObject->pOwner->pFirst; pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        sub_00000001400DE6F0(pObject, pNode);
    }
}
