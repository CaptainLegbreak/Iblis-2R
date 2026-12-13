// Adds every node of the owner's chain to this object's set (keyed by node pointer).
struct Node_14052A860
{
    char unk0x000[0x1B8];
    Node_14052A860* pNext;   // 0x1B8
};
struct Holder_14052A860
{
    char unk0x000[0x868];
    Node_14052A860* pFirst;   // 0x868
};
struct Source_14052A860
{
    char unk0x00[0x70];
    Holder_14052A860* pHolder;   // 0x70
};
struct Piecewise_14052A860
{
};
struct KeyArgs_14052A860
{
    Node_14052A860* const* ppKey;
};
struct InsertResult_14052A860
{
    void* pNode;
    bool bInserted;
};
struct Set_14052A860
{
    char unk0x00[0x48];
    char set[0x10];   // 0x48
};
void sub_0000000140537990(void* pSet, InsertResult_14052A860* pResult, int nUnused, KeyArgs_14052A860* pArgs);   // 0x0000000140537990

// 0x000000014052A860
void sub_000000014052A860(Set_14052A860* pThis, Source_14052A860** ppSource)
{
    Holder_14052A860* pHolder = (*ppSource)->pHolder;
    if (!pHolder)
        return;
    for (Node_14052A860* pNode = pHolder->pFirst; pNode; pNode = pNode->pNext)
    {
        Node_14052A860* pKey = pNode;
        KeyArgs_14052A860 args = { &pKey };
        InsertResult_14052A860 result;
        int nUnused;
        sub_0000000140537990(pThis->set, &result, nUnused, &args);
    }
}
