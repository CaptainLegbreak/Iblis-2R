#include "D2Assert.h"

struct Owner_140141550;

struct Node_140141550
{
    void* pData;                            // 0x00
    Node_140141550* pNext;                  // 0x08
};

struct Owner_140141550
{
    char unk0x00[0xC0];
    Node_140141550* pFirst;                 // 0xC0
};

void sub_000000014010D840(void* pData, Owner_140141550* pOwner, int nValue);   // 0x000000014010D840

// Calls 0x14010D840 with each entry of the list at 0xC0, the owner and the value.
// 0x0000000140141550
void sub_0000000140141550(Owner_140141550* pOwner, int nValue)
{
    D2_ASSERT(pOwner);
    for (Node_140141550* pNode = pOwner->pFirst; pNode; )
    {
        Node_140141550* pNext = pNode->pNext;
        sub_000000014010D840(pNode->pData, pOwner, nValue);
        pNode = pNext;
    }
}
