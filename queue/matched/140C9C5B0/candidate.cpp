struct Allocator_140C9C5B0;

struct AllocatorVTable_140C9C5B0
{
    void (*pfUnk00)();
    void* (*pfAlloc)(Allocator_140C9C5B0* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Allocator_140C9C5B0
{
    const AllocatorVTable_140C9C5B0* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140C9C660
{
    char aData[0x68];
};

Object_140C9C660* sub_0000000140C9C660(Object_140C9C660* pThis, const Object_140C9C660* pOther);   // 0x0000000140C9C660

struct Node_140C9C5B0
{
    Node_140C9C5B0* pParent;                // 0x00
    Node_140C9C5B0* pLeft;                  // 0x08
    Node_140C9C5B0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    char unk0x19[0x20 - 0x19];
    unsigned char nKey;                     // 0x20
    char unk0x21[0x28 - 0x21];
    Object_140C9C660 tValue;                // 0x28
};

struct Tree_140C9C5B0
{
    Node_140C9C5B0* CopyNodes(const Node_140C9C5B0* pSource, Node_140C9C5B0* pParent);
};

// Copies a subtree: each node gets a copy of the key and value, its parent, both copied children and its colour.
// 0x0000000140C9C5B0
Node_140C9C5B0* Tree_140C9C5B0::CopyNodes(const Node_140C9C5B0* pSource, Node_140C9C5B0* pParent)
{
    if (!pSource)
        return nullptr;
    Allocator_140C9C5B0* pAllocator = reinterpret_cast<Allocator_140C9C5B0*>(sub_0000000140B3AC60());
    void* (*pfAlloc)(Allocator_140C9C5B0*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140C9C5B0* pNode = (Node_140C9C5B0*)pfAlloc(pAllocator, sizeof(Node_140C9C5B0), 16);
    pNode->nKey = pSource->nKey;
    sub_0000000140C9C660(&pNode->tValue, &pSource->tValue);
    pNode->pParent = pParent;
    pNode->pLeft = CopyNodes(pSource->pLeft, pNode);
    pNode->pRight = CopyNodes(pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
