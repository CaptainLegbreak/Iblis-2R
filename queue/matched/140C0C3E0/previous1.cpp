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
extern char g_00000001417CC7D0[];   // 0x00000001417CC7D0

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

struct Object_141193420
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned char n10, n11, n12, n13;   // 0x10
    unsigned int n14, n18;   // 0x14
    unsigned char n1C, n1D, n1E, n1F;   // 0x1C
    unsigned long long n20;   // 0x20
    unsigned char n28, n29, n2A, n2B;   // 0x28
    char pad2C[0x4];

    Object_141193420()
    {
        pVtbl = g_00000001417CC7D0;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n1D = 0;
        n1E = 0;
        n1F = 0;
        n28 = 0;
        n29 = 0;
        n2A = 0;
        n2B = 0;
        n20 = 0;
        n10 = 0;
        n11 = 0;
        n12 = 0;
        n13 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// LTCG inlined 0x141193420 (the object's create function) here.
inline Object_141193420* sub_0000000141193420()
{
    return new (GetAllocator()->Allocate(0x30, 0x10)) Object_141193420;
}

struct Owner_140C0C3E0
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];               // 0x10
    char unk0x14[4];
    Object_141193420* pObject;              // 0x18
};

// Returns the owner's object, creating it on first use, and marks it present.
// 0x0000000140C0C3E0
Object_141193420* sub_0000000140C0C3E0(Owner_140C0C3E0* pOwner)
{
    pOwner->aHasBits[0] |= 1;
    if (pOwner->pObject == nullptr)
    {
        Object_141193420* pObject = sub_0000000141193420();
        pOwner->pObject = pObject;
    }
    return pOwner->pObject;
}
