struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_0000000140CB9220
{
    char data[488];
};

void sub_0000000140CB9220(Element_0000000140CB9220* pFirst, Element_0000000140CB9220* pLast);   // 0x0000000140CB9220

// Array of 488-byte elements; a negative capacity marks storage it does not own.
struct Array_140D1B420
{
    Element_0000000140CB9220* data;         // 0x00
    unsigned long long count;               // 0x08
    long long capacity;                     // 0x10

    ~Array_140D1B420()
    {
        sub_0000000140CB9220(data, data + count);
        if (capacity >= 0)
        {
            Element_0000000140CB9220* memory = data;
            sub_0000000140BB4BD0()->Free(memory);
            data = 0;
        }
    }
};

struct Node_140D1B420
{
    void* pParent;                          // 0x00
    Node_140D1B420* pLeft;                  // 0x08
    Node_140D1B420* pRight;                 // 0x10
    char aKey[0x10];                        // 0x18
    Array_140D1B420 tValue;                 // 0x28
};

struct Tree_140D1B420
{
    void EraseTree(Node_140D1B420* pNode);
};

// Frees a subtree: recurses into one child, walks down the other, destroying each node's array and the node.
// 0x0000000140D1B420
void Tree_140D1B420::EraseTree(Node_140D1B420* pNode)
{
    while (pNode)
    {
        EraseTree(pNode->pLeft);
        Node_140D1B420* pNext = pNode->pRight;
        pNode->tValue.~Array_140D1B420();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
