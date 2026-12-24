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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_00000001417E69F8[];   // 0x00000001417E69F8

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_141254220
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned long long n18;   // 0x18
    unsigned long long n20;   // 0x20
    unsigned char n28, n29, n2A, n2B;   // 0x28
    char pad2C[0x4];
    unsigned long long n30;   // 0x30
    unsigned char n38;   // 0x38
    char pad39[0x7];

    Object_141254220()
    {
        pVtbl = (char*)g_00000001417E69F8;
        n08 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n29 = 0;
        n2A = 0;
        n2B = 0;
        n10 = 0;
        n30 = 0;
        n38 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x0000000141254220
Object_141254220* sub_0000000141254220()
{
    return new (GetAllocator()->Allocate(0x40, 0x10)) Object_141254220;
}
