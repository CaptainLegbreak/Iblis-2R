struct Node_140211130
{
    short* pKey;
    Node_140211130* pNext;
    char unk0x10[0x44 - 0x10];
    int nSlot;                              // 0x44
};

struct List_140211130
{
    Node_140211130* pHead;
};

struct Owner_140211130
{
    char unk0x00[0x100];
    List_140211130* pList;                  // 0x100
};

// 0x0000000140211130
bool sub_0000000140211130(Owner_140211130* pOwner, int nKey)
{
    if (!pOwner)
        return false;
    if (pOwner->pList)
    {
        for (Node_140211130* pNode = pOwner->pList->pHead; pNode; pNode = pNode->pNext)
        {
            if (*pNode->pKey == nKey && pNode->nSlot == -1)
                return true;
        }
    }
    return false;
}
