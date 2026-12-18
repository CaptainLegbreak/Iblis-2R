// DebugPanel.cpp: blz::map's recursive subtree erase (SGI rb-tree _M_erase: parent +0, left +8, right +0x10):
// erases the left subtree recursively, walks right, destroying each node's value (0x1401D08C0) and freeing the
// node through the global allocator.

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

struct sub_00000001401D5480_Value
{
    ~sub_00000001401D5480_Value();   // 0x00000001401D08C0
};

struct sub_00000001401D5480_Node
{
    sub_00000001401D5480_Node* pParent;                // +0x00
    sub_00000001401D5480_Node* pLeft;                  // +0x08
    sub_00000001401D5480_Node* pRight;                 // +0x10
    unsigned long long nColor;                         // +0x18
    unsigned long long nKey;                           // +0x20
    sub_00000001401D5480_Value tValue;                 // +0x28
};

struct sub_00000001401D5480_Map
{
    void Erase(sub_00000001401D5480_Node* pNode);
};

// 0x00000001401D5480
void sub_00000001401D5480_Map::Erase(sub_00000001401D5480_Node* pNode)
{
    while (pNode)
    {
        Erase(pNode->pLeft);
        sub_00000001401D5480_Node* pNext = pNode->pRight;
        pNode->tValue.~sub_00000001401D5480_Value();
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pNode);
        pNode = pNext;
    }
}
