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
extern char g_0000000141751838[];   // 0x0000000141751838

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

struct Object_140C82B70
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned short n18;   // 0x18
    char pad1A[0x2];
    unsigned char n1C, n1D, n1E, n1F, n20, n21, n22, n23;   // 0x1C
    char pad24[0x4];

    Object_140C82B70()
    {
        pVtbl = g_0000000141751838;
        n08 = 0;
        n10 = 0;
        n18 = 0;
        n1C = 0;
        n1D = 0;
        n1E = 0;
        n1F = 0;
        n20 = 0;
        n21 = 0;
        n22 = 0;
        n23 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_140C82B70
{
    char aPad0[0x10];
    unsigned int nFlags;                // 0x10
    char aPad14[0x90 - 0x14];
    Object_140C82B70* pObject;          // 0x90
};

// Marks the owner (flag 0x2000) and returns its object at +0x90, creating it on first use.
// 0x0000000140C82B70
Object_140C82B70* sub_0000000140C82B70(Owner_140C82B70* pOwner)
{
    pOwner->nFlags |= 0x2000;
    if (!pOwner->pObject)
        pOwner->pObject = new (GetAllocator()->Allocate(0x28, 0x10)) Object_140C82B70;
    return pOwner->pObject;
}
