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
extern char g_0000000141750D68[];   // 0x0000000141750D68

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

struct Object_140713BB0
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned char n10, n11, n12, n13;   // 0x10
    unsigned int n14;   // 0x14
    unsigned int n18;   // 0x18
    unsigned short n1C;   // 0x1C
    char pad1E[0x2];
    unsigned char n20, n21, n22, n23;   // 0x20
    char pad24[0x4];

    Object_140713BB0()
    {
        pVtbl = g_0000000141750D68;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n21 = 0;
        n22 = 0;
        n23 = 0;
        n10 = 0;
        n11 = 0;
        n12 = 0;
        n13 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_140713BB0
{
    char pad00[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x64];
    Object_140713BB0* pObject;   // 0x78
};

// Marks flag 0x1000 and returns the owner's object at +0x78, creating it on the default allocator the first time.
// 0x0000000140713BB0
Object_140713BB0* sub_0000000140713BB0(Owner_140713BB0* pOwner)
{
    pOwner->nFlags |= 0x1000;
    if (!pOwner->pObject)
    {
        pOwner->pObject = new (GetAllocator()->Allocate(0x28, 0x10)) Object_140713BB0;
    }
    return pOwner->pObject;
}
