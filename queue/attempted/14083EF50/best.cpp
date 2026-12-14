struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Tree;
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0

struct OwnedTree_14083EF50
{
    char aTree[0x30];
    ~OwnedTree_14083EF50() { sub_00000001401046B0(reinterpret_cast<Tree*>(aTree)); }
};

struct Buffer_14083EF50
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (negative: borrowed)
    ~Buffer_14083EF50()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct Object_14083EF50
{
    void* pVtbl;                            // 0x00
    Buffer_14083EF50 buffer;                // 0x08
    char unk0x20[0x9B0];
    OwnedTree_14083EF50 tree;               // 0x9D0
};

// Scalar deleting destructor: destroys the tree, frees the owned buffer unless it is borrowed, then frees the object.
// 0x000000014083EF50
Object_14083EF50* sub_000000014083EF50(Object_14083EF50* pObject, unsigned int nFlags)
{
    pObject->~Object_14083EF50();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject != nullptr)
            pAllocator->Free(pObject);
    }
    return pObject;
}
