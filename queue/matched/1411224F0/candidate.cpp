struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined operator new/delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Table_1411224F0
{
    unsigned long long nBuckets;         // 0x00
    void* pFirst;                        // 0x08
    void* pBuckets;                      // 0x10
    float fMaxLoad;                      // 0x18
};

// Allocates an empty table (8 buckets, max load 1.0) and stores it in *ppOut (null when the allocation fails).
// 0x00000001411224F0
Table_1411224F0** sub_00000001411224F0(Table_1411224F0** ppOut)
{
    Table_1411224F0* p = static_cast<Table_1411224F0*>(GetAllocator()->Alloc(0x20, 0x10));
    if (p)
    {
        p->nBuckets = 8;
        p->pBuckets = 0;
        p->pFirst = 0;
        p->fMaxLoad = 1.0f;
        *ppOut = p;
        return ppOut;
    }
    *ppOut = 0;
    return ppOut;
}
