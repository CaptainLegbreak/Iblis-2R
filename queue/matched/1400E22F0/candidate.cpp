// Clears the flag byte of each of the 20 two-byte slots held by the object at +0x78.
#include "D2Assert.h"

struct sub_00000001400E22F0_Slot
{
    bool bActive;       // 0x00
    char nValue;        // 0x01
};

struct sub_00000001400E22F0_Owner
{
    sub_00000001400E22F0_Slot aSlots[20];   // 0x00
};

struct sub_00000001400E22F0_Object
{
    char _unk0x00[0x78];
    sub_00000001400E22F0_Owner* pOwner;     // 0x78
};

// 0x00000001400E22F0
void sub_00000001400E22F0(sub_00000001400E22F0_Object* pObject)
{
    D2_ASSERT(pObject && pObject->pOwner);

    sub_00000001400E22F0_Owner* pOwner = pObject->pOwner;
    for (int i = 0; i < 20; i++)
        pOwner->aSlots[i].bActive = false;
}
