#include "D2Assert.h"

struct Key_14028FAC0
{
    short nClass;
};

struct Node_14028FAC0
{
    Key_14028FAC0* pKey;                    // 0x00
    Node_14028FAC0* pNext;                  // 0x08
    char unk0x10[0x44 - 0x10];
    int nId;                                // 0x44
};

struct List_14028FAC0
{
    Node_14028FAC0* pHead;
};

struct Unit_14028FAC0
{
    char unk0x00[0x100];
    List_14028FAC0* pList;                  // 0x100
};

// Finds the node of the unit's list with the given class and id.
// 0x000000014028FAC0
Node_14028FAC0* sub_000000014028FAC0(Unit_14028FAC0* pUnit, short nClass, int nId)
{
    D2_ASSERT(pUnit);
    if (pUnit->pList)
    {
        for (Node_14028FAC0* pNode = pUnit->pList->pHead; pNode; pNode = pNode->pNext)
        {
            if (pNode->pKey->nClass == nClass && pNode->nId == nId)
                return pNode;
        }
    }
    return nullptr;
}
