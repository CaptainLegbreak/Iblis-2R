// Sets flag 1 and returns the lazily made helper object, creating it (0x28 bytes, 16-aligned, from the default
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

inline IAllocator* GetAllocator_0000000141171420()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern char g_00000001417CBE30[];   // 0x00000001417CBE30

struct Helper_0000000141171420
{
    const void* pVtbl;                      // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned char n20;                      // 0x20
    char pad21[0x7];

    Helper_0000000141171420()
    {
        pVtbl = g_00000001417CBE30;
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

struct Owner_0000000141171420
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0x04];
    Helper_0000000141171420* pHelper;       // 0x18
};

// 0x0000000141171420
Helper_0000000141171420* sub_0000000141171420(Owner_0000000141171420* pThis)
{
    pThis->nFlags |= 1;
    if (!pThis->pHelper)
    {
        void* pMemory = GetAllocator_0000000141171420()->Alloc(0x28, 0x10);
        Helper_0000000141171420* p = pMemory ? new (pMemory) Helper_0000000141171420() : 0;
        pThis->pHelper = p;
    }
    return pThis->pHelper;
}
