struct Node_140B7F430
{
    char unk0x00[0x10];
    Node_140B7F430* pNext;                  // 0x10
};

struct Owner_140B7F430
{
    char unk0x00[0x10];
    Node_140B7F430* pFirst;                 // 0x10
    char unk0x18[0x38];
    int nActive;                            // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
};

int sub_0000000140B7F390(Node_140B7F430* pNode);   // 0x0000000140B7F390

// 0x0000000140B7F430
int sub_0000000140B7F430(Owner_140B7F430* pOwner, void* pArg, int nFlags)
{
    int nResult = 0;
    if (nFlags || pArg)
        return 2;

    if (!pOwner->nActive)
        return 0;

    for (Node_140B7F430* pNode = pOwner->pFirst; pNode; pNode = pNode->pNext)
    {
        int nError = sub_0000000140B7F390(pNode);
        if (nError)
            nResult = nError;
    }

    if (!nResult)
    {
        pOwner->nActive = 0;
        pOwner->p58 = nullptr;
        pOwner->p60 = nullptr;
    }
    return nResult;
}
