struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};

struct sub_0000000140427650_Node
{
    int nType;                              // 0x000
    char unk0x004[0x4];
    Unit* pUnit;       // 0x008
    char unk0x010[0x300];
    sub_0000000140427650_Node* pNext;       // 0x310
};

struct sub_0000000140427650_List
{
    sub_0000000140427650_Node* pHead;       // 0x00
};

struct sub_0000000140427650_Game
{
    char unk0x0000[0x21D8];
    sub_0000000140427650_List* pList;       // 0x21D8
};

struct sub_0000000140427650_Context
{
    sub_0000000140427650_Game* pGame;       // 0x00
    Unit* pUnit;       // 0x08
};

void sub_0000000140365E40(Unit* pUnit, Unit* pOther, int nMode);   // 0x0000000140365E40
void sub_000000014027F320(Unit* pUnit, int nMode);   // 0x000000014027F320

inline sub_0000000140427650_Node* FindNode_140427650(sub_0000000140427650_Game* pGame, int nType)
{
    if (!pGame->pList)
        return nullptr;
    for (sub_0000000140427650_Node* pNode = pGame->pList->pHead; pNode; pNode = pNode->pNext)
    {
        if (pNode->nType == nType)
            return pNode;
    }
    return nullptr;
}

// 0x0000000140427650
void sub_0000000140427650(sub_0000000140427650_Context* pContext)
{
    sub_0000000140427650_Node* pNode = FindNode_140427650(pContext->pGame, 4);
    if (pNode)
    {
        sub_0000000140365E40(pNode->pUnit, pContext->pUnit, 4);
        return;
    }
    if (pContext->pUnit && pContext->pUnit->mode == 2)
        return;
    sub_000000014027F320(pContext->pUnit, 2);
}
