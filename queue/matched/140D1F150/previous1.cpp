struct TreeNode_140CF2D80; struct Tree_140CF2D80;
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140CF2D80(Tree_140CF2D80* pTree, TreeNode_140CF2D80* pNode);   // 0x0000000140CF2D80

// Scalar deleting destructor (compiler-made in the original): frees the children at +0x48, then the object when
// asked to. The object stays a plain pointer here: written as a struct access, the compiler drops the null check
// before the free that the original keeps.
// 0x0000000140D1F150
void* sub_0000000140D1F150(void* pObject, unsigned int nFlags)
{
    void** ppChildren = reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x48);
    sub_0000000140CF2D80(reinterpret_cast<Tree_140CF2D80*>(ppChildren), reinterpret_cast<TreeNode_140CF2D80*>(*ppChildren));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
