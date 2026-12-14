// 0x00000001400E29A0  calls 0x1400DE6F0 for each entry of a list held at +0x440 of the object at +0x78

#include "D2Assert.h"

struct sub_00000001400E29A0_Node
{
    char _unk0x00[0xB0];
    sub_00000001400E29A0_Node* pNext;   // 0xB0
};

struct sub_00000001400E29A0_Owner
{
    char _unk0x00[0x440];
    sub_00000001400E29A0_Node* pFirst;  // 0x440
};

struct sub_00000001400E29A0_Object
{
    char _unk0x00[0x78];
    sub_00000001400E29A0_Owner* pOwner; // 0x78
};

void sub_00000001400DE6F0(sub_00000001400E29A0_Object* pObject, sub_00000001400E29A0_Node* pNode);   // 0x00000001400DE6F0

// 0x00000001400E29A0
void sub_00000001400E29A0(sub_00000001400E29A0_Object* pObject)
{
    D2_ASSERT(pObject && pObject->pOwner);

    sub_00000001400E29A0_Node* pNext;
    for (sub_00000001400E29A0_Node* pNode = pObject->pOwner->pFirst; pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        sub_00000001400DE6F0(pObject, pNode);
    }
}
