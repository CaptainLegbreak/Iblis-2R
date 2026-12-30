#include "D2Assert.h"

struct Key_140248AB0
{
    short nClass;
};

struct Node_140248AB0
{
    Key_140248AB0* pKey;                    // 0x00
    Node_140248AB0* pNext;                  // 0x08
    char unk0x10[0x4C - 0x10];
    int nId;                                // 0x4C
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

__forceinline Node_140248AB0* SKILLLIST_GetSkill(List_140248AB0* pList, int nClass, int nId)
{
    if (!pList)
        return nullptr;
    Node_140248AB0* pNode = pList->pHead;
    if (!pNode)
        return nullptr;
    while (pNode)
    {
        if (pNode->pKey->nClass == nClass && pNode->nId == nId)
            return pNode;
        pNode = pNode->pNext;
    }
    return nullptr;
}

inline List_140248AB0* UNITS_GetSkillList(Unit_140248AB0* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pList;
}

// Finds the node of the unit's list with the given class and id.
// 0x0000000140248AB0
Node_140248AB0* sub_0000000140248AB0(Unit_140248AB0* pUnit, int nClass, int nId)
{
    return SKILLLIST_GetSkill(UNITS_GetSkillList(pUnit), nClass, nId);
}
