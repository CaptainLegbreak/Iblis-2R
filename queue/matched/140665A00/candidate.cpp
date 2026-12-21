struct Item_140665A00
{
    char unk0x00[0x30];
};

struct sub_1406659D0_Node
{
    char pad0[0x10];
    sub_1406659D0_Node* pNext;
    Item_140665A00* pItems;                 // 0x18
    int nCount;
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001406659D0
__declspec(noinline) int sub_00000001406659D0(sub_1406659D0_Node* pNode)
{
    return pNode->nCount + (pNode->pNext ? sub_00000001406659D0(pNode->pNext) : 0);
}
}



// Inlined copy of 0x1406659D0: items in this node and every node after it.
inline int CountFrom_140665A00(sub_1406659D0_Node* pNode)
{
    return pNode->nCount + (pNode->pNext ? sub_00000001406659D0(pNode->pNext) : 0);
}

// Gives item nIndex counted from the end of the chain (the later nodes hold the lower indices), or null past the end.
// 0x0000000140665A00
Item_140665A00* sub_0000000140665A00(sub_1406659D0_Node* pNode, int nIndex)
{
    for (;;)
    {
        sub_1406659D0_Node* pNext = pNode->pNext;
        int nAfter = pNext ? CountFrom_140665A00(pNext) : 0;
        if (nIndex >= nAfter)
        {
            nIndex -= nAfter;
            break;
        }
        pNode = pNext;
    }
    if (nIndex < pNode->nCount)
        return &pNode->pItems[nIndex];
    return nullptr;
}
