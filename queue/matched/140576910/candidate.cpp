// Swaps two components of an EnTT storage: a tree and a small vector.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TreeNode
{
    void* pUnknown00;               // 0x00
    TreeNode* pRight;               // 0x08
    TreeNode* pLeft;                // 0x10
};
void sub_00000001401047C0(void* pTree, TreeNode* pNode);   // 0x00000001401047C0

struct Object_14057D5C0
{
    char unk0x00[0x10];
    TreeNode* pRoot;                // 0x10
    char unk0x18[0x38 - 0x18];
    void* pData;                    // 0x38
    unsigned long long nSize;       // 0x40
    long long nCapacity;            // 0x48, negative when the storage is not owned
    char aInline[0x88 - 0x50];      // 0x50

    Object_14057D5C0(Object_14057D5C0&& other) noexcept;   // 0x000000014057D460
    __forceinline ~Object_14057D5C0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
        TreeNode* pNode = pRoot;
        while (pNode)
        {
            sub_00000001401047C0(&pRoot, pNode->pRight);
            TreeNode* pLeft = pNode->pLeft;
            sub_0000000140BB4BD0()->Free(pNode);
            pNode = pLeft;
        }
    }
};

Object_14057D5C0* sub_000000014057D5C0(Object_14057D5C0* pThis, Object_14057D5C0* pOther);   // 0x000000014057D5C0

struct Pool_140576910
{
    char unk0x00[0x38];
    Object_14057D5C0* pElements;                // 0x38
};

// 0x0000000140576910
void sub_0000000140576910(Pool_140576910* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Object_14057D5C0& tA = pPool->pElements[nIndexA];
    Object_14057D5C0& tB = pPool->pElements[nIndexB];
    Object_14057D5C0 tTmp(static_cast<Object_14057D5C0&&>(tA));
    sub_000000014057D5C0(&tA, &tB);
    sub_000000014057D5C0(&tB, &tTmp);
}
