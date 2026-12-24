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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_1410C3500;
void sub_00000001410C3500(Owner_1410C3500* pThis);   // 0x00000001410C3500
// iblis: differs the request stored in the map's node
struct Object_1410C3580;
void sub_00000001410C3580(Object_1410C3580* pObject);   // 0x00000001410C3580
// iblis: differs the request stored in the map's node
struct Node_00000001410C3950;
void sub_00000001410C3950(void* pTree, Node_00000001410C3950* pNode);   // 0x00000001410C3950
// iblis: differs this unit's node type
int sub_0000000140AFF6E0(void* pMulti);   // 0x0000000140AFF6E0
void sub_0000000140AFC2C0();   // 0x0000000140AFC2C0

struct Node_1410C1FD0
{
    Node_1410C1FD0* pParent;                // 0x00
    Node_1410C1FD0* pLeft;                  // 0x08
    Node_1410C1FD0* pRight;                 // 0x10
    unsigned char aKey[0x10];               // 0x18
    unsigned char aValue[0x08];             // 0x28
};

struct Tree_1410C1FD0
{
    Node_1410C1FD0* pRoot;                  // 0x00
    Node_1410C1FD0* pLeftmost;              // 0x08
    Node_1410C1FD0* pRightmost;             // 0x10
    unsigned char unk0x18[8];
    unsigned long long nSize;               // 0x20
};

// Walks the tree in order (the header's rightmost link stops the climb at the end).
static __forceinline Node_1410C1FD0* Next_1410C1FD0(Node_1410C1FD0* pNext)
{
    if (pNext->pRight)
    {
        pNext = pNext->pRight;
        while (pNext->pLeft)
            pNext = pNext->pLeft;
    }
    else
    {
        Node_1410C1FD0* pUp = pNext->pParent;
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

struct Client_1410C1FD0
{
    void* pVtbl;                            // 0x00
    Tree_1410C1FD0 tRequests;               // 0x08
    char unk0x30[0x88 - 0x30];
    void* pMulti;                           // 0x88
};

// 0x00000001410C1FD0
bool sub_00000001410C1FD0(Client_1410C1FD0* pThis)
{
    Tree_1410C1FD0* pTree = &pThis->tRequests;
    for (Node_1410C1FD0* pNode = pTree->pLeftmost; pNode != (Node_1410C1FD0*)pTree; pNode = Next_1410C1FD0(pNode))
        sub_00000001410C3500((Owner_1410C3500*)pNode->aValue);
    for (Node_1410C1FD0* pNode = pTree->pRoot; pNode; )
    {
        sub_00000001410C3950(pTree, (Node_00000001410C3950*)pNode->pLeft);
        Node_1410C1FD0* pNext = pNode->pRight;
        sub_00000001410C3580((Object_1410C3580*)pNode->aValue);
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
    pTree->pLeftmost = (Node_1410C1FD0*)pTree;
    pTree->pRoot = nullptr;
    pTree->nSize = 0;
    pTree->pRightmost = (Node_1410C1FD0*)pTree;
    int nResult = sub_0000000140AFF6E0(pThis->pMulti);
    pThis->pMulti = nullptr;
    sub_0000000140AFC2C0();
    return nResult == 0;
}
