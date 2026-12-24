#include "D2Assert.h"

struct Unit_1400EE480;

struct Node_14011C130
{
    void* pData;                            // 0x00
    Node_14011C130* pNext;                  // 0x08
};

struct Unit_1400EE480
{
    char unk0x00[0xC0];
    Node_14011C130* pFirst;                 // 0xC0
};

void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce);   // 0x00000001400EE480

// Calls 0x1400EE480 with each entry of the list at 0xC0, the owner and the value.
// 0x000000014011C130
void sub_000000014011C130(Unit_1400EE480* pOwner, int nValue)
{
    D2_ASSERT(pOwner);
    for (Node_14011C130* pNode = pOwner->pFirst; pNode; )
    {
        Node_14011C130* pNext = pNode->pNext;
        sub_00000001400EE480(pNode->pData, pOwner, nValue);
        pNode = pNext;
    }
}
