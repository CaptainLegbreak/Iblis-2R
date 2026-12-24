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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator new/delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Table_14109DDC0
{
    unsigned long long nBuckets;         // 0x00
    void* pFirst;                        // 0x08
    void* pBuckets;                      // 0x10
    float fMaxLoad;                      // 0x18
};

// Allocates an empty table (8 buckets, max load 1.0) and stores it in *ppOut (null when the allocation fails).
// 0x000000014109DDC0
Table_14109DDC0** sub_000000014109DDC0(Table_14109DDC0** ppOut)
{
    Table_14109DDC0* p = static_cast<Table_14109DDC0*>(GetAllocator()->Alloc(0x20, 0x10));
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
