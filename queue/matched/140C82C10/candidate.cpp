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
extern char g_0000000141750688[];   // 0x0000000141750688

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

#pragma pack(push, 4)
struct Object_140C82C10
{
    const void* pVtbl;   // 0x00
    void* p08;           // 0x08
    unsigned int n10;    // 0x10
    unsigned long long n14;   // 0x14
    unsigned long long n1C;   // 0x1C
    unsigned long long n24;   // 0x24
    unsigned long long n2C;   // 0x2C
    unsigned long long n34;   // 0x34
    unsigned int n3C;    // 0x3C
    void* p40;           // 0x40
    void* p48;           // 0x48
    void* p50;           // 0x50
    void* p58;           // 0x58
    void* p60;           // 0x60
    void* p68;           // 0x68
    void* p70;           // 0x70
    unsigned int n78;    // 0x78
    char pad7C[0x4];

    Object_140C82C10()
    {
        pVtbl = g_0000000141750688;
        p08 = 0;
        n14 = 0;
        n1C = 0;
        n24 = 0;
        n3C = 0;
        n2C = 0;
        n34 = 0;
        p40 = 0;
        p48 = 0;
        p50 = 0;
        p58 = 0;
        p60 = 0;
        p68 = 0;
        p70 = 0;
        n78 = 0;
        n10 = 0;
    }
};
#pragma pack(pop)

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_140C82C10
{
    char pad00[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x84];
    Object_140C82C10* pObject;   // 0x98
};

// Marks flag 0x4000 and returns the owner's object at +0x98, creating it on the default allocator the first time.
// 0x0000000140C82C10
Object_140C82C10* sub_0000000140C82C10(Owner_140C82C10* pOwner)
{
    pOwner->nFlags |= 0x4000;
    if (!pOwner->pObject)
    {
        pOwner->pObject = new (GetAllocator()->Allocate(0x80, 0x10)) Object_140C82C10;
    }
    return pOwner->pObject;
}
