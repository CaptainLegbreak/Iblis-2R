// Looks a key up in the context's tree; when found, copies the stored byte buffer and hands it to the callback,
// then frees the copy.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Bytes_140A5F6B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Bytes_140A5F6B0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~Bytes_140A5F6B0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
void sub_0000000140A60160(Bytes_140A5F6B0* pThis, const Bytes_140A5F6B0* pOther);   // 0x0000000140A60160
struct Node_140A5F6B0
{
    char aUnk00[0x8];
    Node_140A5F6B0* pLeft;                  // 0x08
    Node_140A5F6B0* pRight;                 // 0x10
    char aUnk18[0x8];
    unsigned long long nKey;                // 0x20
    Bytes_140A5F6B0 tValue;                 // 0x28
};
struct Tree_140A5F6B0
{
    Node_140A5F6B0* pRoot;
};
struct Store_140A5F6B0
{
    char aUnk00[0xC8];
    Tree_140A5F6B0 tTree;                   // 0xC8
};
struct Context_140A5F6B0
{
    char aUnk00[0x40];
    Store_140A5F6B0* pStore;                // 0x40
};
typedef void (*Callback_140A5F6B0)(void* pData, int nSize);
inline Node_140A5F6B0* Find_140A5F6B0(Tree_140A5F6B0* pTree, unsigned long long nKey)
{
    Node_140A5F6B0* pEnd = reinterpret_cast<Node_140A5F6B0*>(pTree);
    Node_140A5F6B0* pResult = pEnd;
    for (Node_140A5F6B0* pNode = pTree->pRoot; pNode;)
    {
        if (pNode->nKey < nKey)
            pNode = pNode->pRight;
        else
        {
            pResult = pNode;
            pNode = pNode->pLeft;
        }
    }
    if (pResult == pEnd || nKey < pResult->nKey)
        return nullptr;
    return pResult;
}
// 0x0000000140A5F6B0
void sub_0000000140A5F6B0(const unsigned long long* pKey, Callback_140A5F6B0 pfnCallback, Context_140A5F6B0* pContext)
{
    Bytes_140A5F6B0 tCopy;
    Tree_140A5F6B0* pTree = &pContext->pStore->tTree;
    if (pTree->pRoot)
    {
        Node_140A5F6B0* pNode = Find_140A5F6B0(pTree, *pKey);
        if (pNode)
        {
            sub_0000000140A60160(&tCopy, &pNode->tValue);
            pfnCallback(tCopy.pData, static_cast<int>(tCopy.nSize));
        }
    }
}
