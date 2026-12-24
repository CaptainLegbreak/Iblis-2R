#include "D2Assert.h"

struct Key_140248AB0
{
    short nClass;
};

struct Node_140248AB0
{
    Key_140248AB0* pKey;                    // 0x00
    Node_140248AB0* pNext;                  // 0x08
    char unk0x10[0x44 - 0x10];
    int nId;                                // 0x44
};

struct List_140248AB0
{
    Node_140248AB0* pHead;
};

struct Unit_140248AB0
{
    char unk0x00[0x100];
    List_140248AB0* pList;                  // 0x100
};

// Finds the node of the unit's list with the given class and id.
// 0x0000000140248AB0
Node_140248AB0* sub_0000000140248AB0(Unit_140248AB0* pUnit, short nClass, int nId)
{
    D2_ASSERT(pUnit);
    if (pUnit->pList)
    {
        for (Node_140248AB0* pNode = pUnit->pList->pHead; pNode; pNode = pNode->pNext)
        {
            if (pNode->pKey->nClass == nClass && pNode->nId == nId)
                return pNode;
        }
    }
    return nullptr;
}
