// Sets flag 2 and returns the lazily made helper object, creating it (0x28 bytes, 16-aligned, from the default
// allocator) on first use; a failed allocation leaves the pointer null.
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

inline IAllocator* GetAllocator_0000000140C35770()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Helper_0000000140C35770
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    Helper_0000000140C35770()
    {
        pVtbl = g_00000001417CBF80;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n10 = 0;
    }
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Owner_0000000140C35770
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0x0C];
    Helper_0000000140C35770* pHelper;       // 0x20
};

// 0x0000000140C35770
Helper_0000000140C35770* sub_0000000140C35770(Owner_0000000140C35770* pThis)
{
    pThis->nFlags |= 2;
    if (!pThis->pHelper)
    {
        void* pMemory = GetAllocator_0000000140C35770()->Alloc(0x28, 0x10);
        Helper_0000000140C35770* p = pMemory ? new (pMemory) Helper_0000000140C35770() : 0;
        pThis->pHelper = p;
    }
    return pThis->pHelper;
}
