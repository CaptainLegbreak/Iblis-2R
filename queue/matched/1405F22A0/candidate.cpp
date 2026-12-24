// Removes one node from a doubly linked list: unlinks it, frees the node's array buffer when it owns one, frees the
// node and lowers the list's count.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1405F22A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;

    ~Array_1405F22A0()
    {
        if (!bInline)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Node_1405F22A0
{
    Node_1405F22A0* pNext;                  // 0x00
    Node_1405F22A0* pPrev;                  // 0x08
    void* pUnk0x10;                         // 0x10
    Array_1405F22A0 tArray;                 // 0x18
};

struct List_1405F22A0
{
    Node_1405F22A0* pNext;                  // 0x00
    Node_1405F22A0* pPrev;                  // 0x08
    unsigned long long nCount;              // 0x10
};

// 0x00000001405F22A0
void sub_00000001405F22A0(List_1405F22A0* pList, Node_1405F22A0* pNode)
{
    pNode->pNext->pPrev = pNode->pPrev;
    pNode->pPrev->pNext = pNode->pNext;
    pNode->tArray.~Array_1405F22A0();
    sub_0000000140B3AC60()->Free(pNode);
    --pList->nCount;
}
