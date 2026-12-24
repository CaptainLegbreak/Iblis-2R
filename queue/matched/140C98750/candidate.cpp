struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_0000000140C3DFE0
{
    char data[488];
};

void sub_0000000140C3DFE0(Element_0000000140C3DFE0* pFirst, Element_0000000140C3DFE0* pLast);   // 0x0000000140C3DFE0

// Array of 488-byte elements; a negative capacity marks storage it does not own.
struct Array_140C98750
{
    Element_0000000140C3DFE0* data;         // 0x00
    unsigned long long count;               // 0x08
    long long capacity;                     // 0x10

    ~Array_140C98750()
    {
        sub_0000000140C3DFE0(data, data + count);
        if (capacity >= 0)
        {
            Element_0000000140C3DFE0* memory = data;
            sub_0000000140B3AC60()->Free(memory);
            data = 0;
        }
    }
};

struct Node_140C98750
{
    void* pParent;                          // 0x00
    Node_140C98750* pLeft;                  // 0x08
    Node_140C98750* pRight;                 // 0x10
    char aKey[0x10];                        // 0x18
    Array_140C98750 tValue;                 // 0x28
};

struct Tree_140C98750
{
    void EraseTree(Node_140C98750* pNode);
};

// Frees a subtree: recurses into one child, walks down the other, destroying each node's array and the node.
// 0x0000000140C98750
void Tree_140C98750::EraseTree(Node_140C98750* pNode)
{
    while (pNode)
    {
        EraseTree(pNode->pLeft);
        Node_140C98750* pNext = pNode->pRight;
        pNode->tValue.~Array_140C98750();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
