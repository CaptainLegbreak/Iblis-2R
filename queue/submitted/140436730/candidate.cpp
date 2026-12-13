#include "D2Assert.h"

struct Node_140436730
{
    int nType;   // 0x00
    char pad4[0x11 - 0x04];
    unsigned char bEnabled;   // 0x11
    char pad12[0x23 - 0x12];
    unsigned char bFirstFlag;   // 0x23
    unsigned char bSecondFlag;   // 0x24
    char pad25[0x28 - 0x25];
    int nMode;   // 0x28
    char pad2C[0x34 - 0x2C];
    int nState;   // 0x34
    char pad38[0x310 - 0x38];
    Node_140436730* pNext;   // 0x310
};
struct NodeList_140436730
{
    Node_140436730* pFirst;   // 0x00
};
struct Owner_140436730
{
    char pad[0x21D8];
    NodeList_140436730* pNodes;   // 0x21D8
};
struct Context_140436730
{
    void* p0;   // 0x00
    Owner_140436730* pOwner;   // 0x08
};

// Finds the type-0x18 node, which must exist and be enabled, and sets its flags, mode 4 and state 1.
// 0x0000000140436730
void sub_0000000140436730(Context_140436730* pContext)
{
    NodeList_140436730* pList = pContext->pOwner->pNodes;
    Node_140436730* pNode = pList ? pList->pFirst : 0;
    while (pNode && pNode->nType != 0x18)
    {
        pNode = pNode->pNext;
    }
    D2_ASSERT(pNode && pNode->bEnabled);
    pNode->bFirstFlag = 1;
    pNode->bSecondFlag = 1;
    pNode->nMode = 4;
    pNode->nState = 1;
}
