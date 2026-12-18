// DebugPanel.cpp: blz::set's recursive subtree copy (SGI rb-tree: parent +0, left +8, right +0x10, colour +0x18,
// value +0x20): clones a node from the global allocator (16-aligned), copies the value,
// links the parent, copies both subtrees and the colour. Here the value is a blz string (+0x20, node 0x48 bytes),
// copy-constructed through 0x140076190.

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

typedef unsigned long long Size;

struct BlzString
{
    char* szData;                                     // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x10];                              // +0x18

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190
    // iblis: differs blz::string's (pointer, length) construction; the tree declares it with untyped arguments

};

struct sub_00000001401D52B0_Node
{
    sub_00000001401D52B0_Node* pParent;                // +0x00
    sub_00000001401D52B0_Node* pLeft;                  // +0x08
    sub_00000001401D52B0_Node* pRight;                 // +0x10
    unsigned char nColor;                              // +0x18
    BlzString tValue;                                  // +0x20
};

struct sub_00000001401D52B0_Map
{
    sub_00000001401D52B0_Node* Copy(const sub_00000001401D52B0_Node* pSource, sub_00000001401D52B0_Node* pParent);
};

// 0x00000001401D52B0
sub_00000001401D52B0_Node* sub_00000001401D52B0_Map::Copy(const sub_00000001401D52B0_Node* pSource, sub_00000001401D52B0_Node* pParent)
{
    if (!pSource)
    {
        return nullptr;
    }

    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    sub_00000001401D52B0_Node* pNode = static_cast<sub_00000001401D52B0_Node*>(pfAlloc(pAllocator, sizeof(sub_00000001401D52B0_Node), 16));
    // non-original: the value's in-place copy construction written as its body (the (pointer, length) build);
    // a placement new on the member keeps a null test the image does not have
    pNode->tValue.Assign(pSource->tValue.szData, pSource->tValue.nLength);
    pNode->pParent = pParent;
    pNode->pLeft = Copy(pSource->pLeft, pNode);
    pNode->pRight = Copy(pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
