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

struct Item_140576910
{
    char unk0x00[0x10];
    TreeNode* pRoot;                // 0x10
    char unk0x18[0x38 - 0x18];
    void* pData;                    // 0x38
    unsigned long long nSize;       // 0x40
    long long nCapacity;            // 0x48, negative when the storage is not owned
    char aInline[0x88 - 0x50];      // 0x50

    Item_140576910(Item_140576910&& other) noexcept;   // 0x000000014057D460
    __forceinline ~Item_140576910()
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

void sub_000000014057D5C0(Item_140576910* pLeft, Item_140576910* pRight);   // 0x000000014057D5C0

struct Object_14057D540
{
    ~Object_14057D540();   // 0x000000014057D540
};

struct Pool_140576820
{
    char unk0x00[0x38];
    Item_140576910* pBegin;                   // 0x38
    Item_140576910* pEnd;                     // 0x40
};

// Removes a component of an EnTT storage by moving the last one into its place and dropping the last.
// 0x0000000140576820
void sub_0000000140576820(Pool_140576820* pPool, unsigned long long nIndex)
{
    Item_140576910 tLast(static_cast<Item_140576910&&>(pPool->pEnd[-1]));
    sub_000000014057D5C0(&pPool->pBegin[nIndex], &tLast);
    reinterpret_cast<Object_14057D540*>(pPool->pEnd - 1)->~Object_14057D540();
    --pPool->pEnd;
}
