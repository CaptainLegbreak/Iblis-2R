// Adds every node of the owner's chain to this object's set (keyed by node pointer).
struct Node_1404BBF80
{
    char unk0x000[0x1B8];
    Node_1404BBF80* pNext;   // 0x1B8
};
struct Holder_1404BBF80
{
    char unk0x000[0x868];
    Node_1404BBF80* pFirst;   // 0x868
};
struct Source_1404BBF80
{
    char unk0x00[0x70];
    Holder_1404BBF80* pHolder;   // 0x70
};
struct Piecewise_1404BBF80
{
};
struct KeyArgs_1404BBF80
{
    Node_1404BBF80* const* ppKey;
};
struct InsertResult_1404BBF80
{
    void* pNode;
    bool bInserted;
};
struct Set_1404BBF80
{
    char unk0x00[0x48];
    char set[0x10];   // 0x48
};
void sub_00000001404C90F0(void* pSet, InsertResult_1404BBF80* pResult, int nUnused, KeyArgs_1404BBF80* pArgs);   // 0x00000001404C90F0

// 0x00000001404BBF80
void sub_00000001404BBF80(Set_1404BBF80* pThis, Source_1404BBF80** ppSource)
{
    Holder_1404BBF80* pHolder = (*ppSource)->pHolder;
    if (!pHolder)
        return;
    for (Node_1404BBF80* pNode = pHolder->pFirst; pNode; pNode = pNode->pNext)
    {
        Node_1404BBF80* pKey = pNode;
        KeyArgs_1404BBF80 args = { &pKey };
        InsertResult_1404BBF80 result;
        int nUnused;
        sub_00000001404C90F0(pThis->set, &result, nUnused, &args);
    }
}
