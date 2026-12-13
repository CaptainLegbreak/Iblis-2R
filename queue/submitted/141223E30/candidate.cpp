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
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0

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

struct Object_141223E30
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned char n10, n11, n12, n13;   // 0x10
    unsigned int n14, n18;   // 0x14
    unsigned char n1C, n1D, n1E, n1F;   // 0x1C
    unsigned char n20, n21, n22, n23;   // 0x20
    char pad24[0x4];

    Object_141223E30()
    {
        pVtbl = g_00000001417E0FB0;
        n20 = 0x53;
        n21 = 0x55;
        n22 = 0x6E;
        n23 = 0x65;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n1D = 0;
        n1E = 0;
        n1F = 0;
        n10 = 0;
        n11 = 0;
        n12 = 0;
        n13 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x0000000141223E30
Object_141223E30* sub_0000000141223E30()
{
    return new (GetAllocator()->Allocate(0x28, 0x10)) Object_141223E30;
}
