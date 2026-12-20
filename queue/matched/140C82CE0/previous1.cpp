// Sets flag 0x8000 and returns the lazily made helper object, creating it (0x28 bytes, 16-aligned, from the default
// allocator) on first use; a failed allocation leaves the pointer null.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141750D68[];   // 0x0000000141750D68

struct Helper_0000000140C82CE0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    short n1C;                              // 0x1C
    int n20;                                // 0x20

    Helper_0000000140C82CE0()
    {
        pVtbl = g_0000000141750D68;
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

struct Owner_0000000140C82CE0
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0xA0 - 0x14];
    Helper_0000000140C82CE0* pHelper;       // 0xA0
};

// 0x0000000140C82CE0
Helper_0000000140C82CE0* sub_0000000140C82CE0(Owner_0000000140C82CE0* pThis)
{
    pThis->nFlags |= 0x8000;
    if (!pThis->pHelper)
    {
        void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
        Helper_0000000140C82CE0* p = pMemory ? new (pMemory) Helper_0000000140C82CE0() : 0;
        pThis->pHelper = p;
    }
    return pThis->pHelper;
}
