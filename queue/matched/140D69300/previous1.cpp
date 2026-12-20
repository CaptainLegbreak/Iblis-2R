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

inline IAllocator* GetAllocator_0000000140D69300()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417A3EF0[];   // 0x00000001417A3EF0

struct Helper_0000000140D69300
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    bool b20;                               // 0x20

    Helper_0000000140D69300()
    {
        pVtbl = g_00000001417A3EF0;
        p08 = 0;
        p10 = 0;
        p18 = 0;
        b20 = false;
    }
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Owner_0000000140D69300
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0x0C];
    Helper_0000000140D69300* pHelper;       // 0x20
};

// 0x0000000140D69300
Helper_0000000140D69300* sub_0000000140D69300(Owner_0000000140D69300* pThis)
{
    pThis->nFlags |= 2;
    if (!pThis->pHelper)
    {
        void* pMemory = GetAllocator_0000000140D69300()->Alloc(0x28, 0x10);
        Helper_0000000140D69300* p = pMemory ? new (pMemory) Helper_0000000140D69300() : 0;
        pThis->pHelper = p;
    }
    return pThis->pHelper;
}
