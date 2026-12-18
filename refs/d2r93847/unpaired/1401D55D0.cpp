// DebugPanel.cpp: blz::map's recursive subtree erase (SGI rb-tree _M_erase: parent +0, left +8, right +0x10):
// erases the left subtree recursively, walks right, destroying each node's value (a blz vector at +0x20 and a
// member at +0x48 destroyed by 0x1408583F0) and freeing the node through the global allocator.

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

struct sub_00000001401D55D0_Member
{
    ~sub_00000001401D55D0_Member();   // 0x00000001408583F0
};

struct sub_00000001401D55D0_Vector
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~sub_00000001401D55D0_Vector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001401D55D0_Value
{
    sub_00000001401D55D0_Vector tVector;               // +0x00
    unsigned long long nUnk18;                         // +0x18
    unsigned long long nUnk20;                         // +0x20
    sub_00000001401D55D0_Member tMember;               // +0x28
};

struct sub_00000001401D55D0_Node
{
    sub_00000001401D55D0_Node* pParent;                // +0x00
    sub_00000001401D55D0_Node* pLeft;                  // +0x08
    sub_00000001401D55D0_Node* pRight;                 // +0x10
    unsigned long long nColor;                         // +0x18
    sub_00000001401D55D0_Value tValue;                 // +0x20
};

struct sub_00000001401D55D0_Map
{
    void Erase(sub_00000001401D55D0_Node* pNode);
};

// 0x00000001401D55D0
void sub_00000001401D55D0_Map::Erase(sub_00000001401D55D0_Node* pNode)
{
    while (pNode)
    {
        Erase(pNode->pLeft);
        sub_00000001401D55D0_Node* pNext = pNode->pRight;
        pNode->tValue.~sub_00000001401D55D0_Value();
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pNode);
        pNode = pNext;
    }
}
