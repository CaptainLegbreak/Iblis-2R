struct Item_1405F60C0
{
    char unk0x00[0x30];
};

struct sub_1405F6090_Node
{
    char pad0[0x10];
    sub_1405F6090_Node* pNext;
    Item_1405F60C0* pItems;                 // 0x18
    int nCount;
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001405F6090
__declspec(noinline) int sub_00000001405F6090(sub_1405F6090_Node* pNode)
{
    return pNode->nCount + (pNode->pNext ? sub_00000001405F6090(pNode->pNext) : 0);
}
}



// Inlined copy of 0x1405F6090: items in this node and every node after it.
inline int CountFrom_1405F60C0(sub_1405F6090_Node* pNode)
{
    return pNode->nCount + (pNode->pNext ? sub_00000001405F6090(pNode->pNext) : 0);
}

// Gives item nIndex counted from the end of the chain (the later nodes hold the lower indices), or null past the end.
// 0x00000001405F60C0
Item_1405F60C0* sub_00000001405F60C0(sub_1405F6090_Node* pNode, int nIndex)
{
    for (;;)
    {
        sub_1405F6090_Node* pNext = pNode->pNext;
        int nAfter = pNext ? CountFrom_1405F60C0(pNext) : 0;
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
