// Shuts the HTTP client down: closes every request in its map, frees the map's nodes, then cleans up the multi handle
// and the library. Returns whether the multi handle cleaned up without an error.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_141147B40;
void sub_0000000141147B40(Owner_141147B40* pThis);   // 0x0000000141147B40
// iblis: differs the request stored in the map's node
struct Object_141147BC0;
void sub_0000000141147BC0(Object_141147BC0* pObject);   // 0x0000000141147BC0
// iblis: differs the request stored in the map's node
struct Node_0000000141147F90;
void sub_0000000141147F90(void* pTree, Node_0000000141147F90* pNode);   // 0x0000000141147F90
// iblis: differs this unit's node type
int sub_0000000140B79650(void* pMulti);   // 0x0000000140B79650
void sub_0000000140B76230();   // 0x0000000140B76230

struct Node_141146610
{
    Node_141146610* pParent;                // 0x00
    Node_141146610* pLeft;                  // 0x08
    Node_141146610* pRight;                 // 0x10
    unsigned char aKey[0x10];               // 0x18
    unsigned char aValue[0x08];             // 0x28
};

struct Tree_141146610
{
    Node_141146610* pRoot;                  // 0x00
    Node_141146610* pLeftmost;              // 0x08
    Node_141146610* pRightmost;             // 0x10
    unsigned char unk0x18[8];
    unsigned long long nSize;               // 0x20
};

// Walks the tree in order (the header's rightmost link stops the climb at the end).
static __forceinline Node_141146610* Next_141146610(Node_141146610* pNext)
{
    if (pNext->pRight)
    {
        pNext = pNext->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
    }
    else
    {
        Node_141146610* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }
    return pNext;
}

struct Client_141146610
{
    void* pVtbl;                            // 0x00
    Tree_141146610 tRequests;               // 0x08
    char unk0x30[0x88 - 0x30];
    void* pMulti;                           // 0x88
};

// 0x0000000141146610
bool sub_0000000141146610(Client_141146610* pThis)
{
    Tree_141146610* pTree = &pThis->tRequests;
    for (Node_141146610* pNode = pTree->pLeftmost; pNode != (Node_141146610*)pTree; pNode = Next_141146610(pNode))
        sub_0000000141147B40((Owner_141147B40*)pNode->aValue);
    for (Node_141146610* pNode = pTree->pRoot; pNode; )
    {
        sub_0000000141147F90(pTree, (Node_0000000141147F90*)pNode->pLeft);
        Node_141146610* pNext = pNode->pRight;
        sub_0000000141147BC0((Object_141147BC0*)pNode->aValue);
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
    pTree->pLeftmost = (Node_141146610*)pTree;
    pTree->pRoot = nullptr;
    pTree->nSize = 0;
    pTree->pRightmost = (Node_141146610*)pTree;
    int nResult = sub_0000000140B79650(pThis->pMulti);
    pThis->pMulti = nullptr;
    sub_0000000140B76230();
    return nResult == 0;
}
