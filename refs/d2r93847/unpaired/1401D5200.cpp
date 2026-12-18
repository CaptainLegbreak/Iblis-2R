// DebugPanel.cpp: blz::map's recursive subtree copy (SGI rb-tree: parent +0, left +8, right +0x10, colour +0x18,
// 8-byte value +0x20): clones a node from the global allocator (0x28 bytes, 16-aligned), copies the value,
// links the parent, copies both subtrees and the colour.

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

struct sub_00000001401D5200_Node
{
    sub_00000001401D5200_Node* pParent;                // +0x00
    sub_00000001401D5200_Node* pLeft;                  // +0x08
    sub_00000001401D5200_Node* pRight;                 // +0x10
    unsigned char nColor;                              // +0x18
    unsigned long long nValue;                         // +0x20
};

struct sub_00000001401D5200_Map
{
    sub_00000001401D5200_Node* Copy(const sub_00000001401D5200_Node* pSource, sub_00000001401D5200_Node* pParent);
};

// 0x00000001401D5200
sub_00000001401D5200_Node* sub_00000001401D5200_Map::Copy(const sub_00000001401D5200_Node* pSource, sub_00000001401D5200_Node* pParent)
{
    if (!pSource)
    {
        return nullptr;
    }

    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    sub_00000001401D5200_Node* pNode = static_cast<sub_00000001401D5200_Node*>(pfAlloc(pAllocator, sizeof(sub_00000001401D5200_Node), 16));
    pNode->nValue = pSource->nValue;
    pNode->pParent = pParent;
    pNode->pLeft = Copy(pSource->pLeft, pNode);
    pNode->pRight = Copy(pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
