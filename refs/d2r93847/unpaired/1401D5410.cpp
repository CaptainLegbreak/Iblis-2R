// DebugPanel.cpp: blz::map's recursive subtree erase (SGI rb-tree _M_erase: parent +0, left +8, right +0x10) for
// a map whose values (+0x28) are maps themselves: each value's destructor erases its own tree from its root
// (0x1401D54F0), then the node is freed through the global allocator.

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct sub_00000001401D54F0_Node;

struct sub_00000001401D54F0_Map
{
    sub_00000001401D54F0_Node* pRoot;                  // +0x00 (the header's parent)

    void Erase(sub_00000001401D54F0_Node* pNode);   // 0x00000001401D54F0

    ~sub_00000001401D54F0_Map()
    {
        Erase(pRoot);
    }
};

struct sub_00000001401D5410_Node
{
    sub_00000001401D5410_Node* pParent;                // +0x00
    sub_00000001401D5410_Node* pLeft;                  // +0x08
    sub_00000001401D5410_Node* pRight;                 // +0x10
    unsigned long long nColor;                         // +0x18
    unsigned long long nKey;                           // +0x20
    sub_00000001401D54F0_Map tValue;                   // +0x28
};

struct sub_00000001401D5410_Map
{
    void Erase(sub_00000001401D5410_Node* pNode);
};

// 0x00000001401D5410
void sub_00000001401D5410_Map::Erase(sub_00000001401D5410_Node* pNode)
{
    while (pNode)
    {
        Erase(pNode->pLeft);
        sub_00000001401D5410_Node* pNext = pNode->pRight;
        pNode->tValue.~sub_00000001401D54F0_Map();
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pNode);
        pNode = pNext;
    }
}
