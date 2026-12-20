struct Allocator_140D1F1C0;

struct AllocatorVTable_140D1F1C0
{
    void (*pfUnk00)();
    void* (*pfAlloc)(Allocator_140D1F1C0* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Allocator_140D1F1C0
{
    const AllocatorVTable_140D1F1C0* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140D1F270
{
    char aData[0x68];
};

Object_140D1F270* sub_0000000140D1F270(Object_140D1F270* pThis, const Object_140D1F270* pOther);   // 0x0000000140D1F270

struct Node_140D1F1C0
{
    Node_140D1F1C0* pParent;                // 0x00
    Node_140D1F1C0* pLeft;                  // 0x08
    Node_140D1F1C0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    char unk0x19[0x20 - 0x19];
    unsigned char nKey;                     // 0x20
    char unk0x21[0x28 - 0x21];
    Object_140D1F270 tValue;                // 0x28
};

struct Tree_140D1F1C0
{
    Node_140D1F1C0* CopyNodes(const Node_140D1F1C0* pSource, Node_140D1F1C0* pParent);
};

// Copies a subtree: each node gets a copy of the key and value, its parent, both copied children and its colour.
// 0x0000000140D1F1C0
Node_140D1F1C0* Tree_140D1F1C0::CopyNodes(const Node_140D1F1C0* pSource, Node_140D1F1C0* pParent)
{
    if (!pSource)
        return nullptr;
    Allocator_140D1F1C0* pAllocator = reinterpret_cast<Allocator_140D1F1C0*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(Allocator_140D1F1C0*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140D1F1C0* pNode = (Node_140D1F1C0*)pfAlloc(pAllocator, sizeof(Node_140D1F1C0), 16);
    pNode->nKey = pSource->nKey;
    sub_0000000140D1F270(&pNode->tValue, &pSource->tValue);
    pNode->pParent = pParent;
    pNode->pLeft = CopyNodes(pSource->pLeft, pNode);
    pNode->pRight = CopyNodes(pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
