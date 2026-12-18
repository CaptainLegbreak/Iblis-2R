// 0x00000001413AE8D0  engine tree vector
// D2R engine: frees a tree of 0x20-byte nodes kept in blz vectors: every node's child vector (+0x08) first
// (recursively), then this vector's buffer unless it is the inline one (capacity's sign bit), which it clears.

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

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct TreeNode;

struct TreeNodeVector
{
    TreeNode* pData;                                   // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10 (sign bit: inline storage)
};

struct TreeNode
{
    void* pValue;                                      // +0x00
    TreeNodeVector tChildren;                          // +0x08
};

// 0x00000001413AE8D0
void sub_00000001413AE8D0(TreeNodeVector* pVector)
{
    TreeNode* const pEnd = pVector->pData + pVector->nSize;
    for (TreeNode* pNode = pVector->pData; pNode != pEnd; ++pNode)
        sub_00000001413AE8D0(&pNode->tChildren);

    if (pVector->nCapacity >= 0)
    {
        void* const pAllocation = pVector->pData;
        DamageAllocator* const pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        pVector->pData = nullptr;
    }
}
