// Sets flag 8 and returns the lazily made helper object, creating it (0x28 bytes, 16-aligned, from the default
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

inline IAllocator* GetAllocator_000000014127B640()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern char g_00000001417ECAC8[];   // 0x00000001417ECAC8

struct Helper_000000014127B640
{
    const void* pVtbl;                      // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned char n20;                      // 0x20
    char pad21[0x7];

    Helper_000000014127B640()
    {
        pVtbl = g_00000001417ECAC8;
        n08 = 0;
        n10 = 0;
        n20 = 0;
        n18 = 0;
    }
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Owner_000000014127B640
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0x1C];
    Helper_000000014127B640* pHelper;       // 0x30
};

// 0x000000014127B640
Helper_000000014127B640* sub_000000014127B640(Owner_000000014127B640* pThis)
{
    pThis->nFlags |= 8;
    if (!pThis->pHelper)
    {
        void* pMemory = GetAllocator_000000014127B640()->Alloc(0x28, 0x10);
        Helper_000000014127B640* p = pMemory ? new (pMemory) Helper_000000014127B640() : 0;
        pThis->pHelper = p;
    }
    return pThis->pHelper;
}
