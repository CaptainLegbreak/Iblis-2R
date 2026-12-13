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
extern char g_000000014174AFB0[];   // 0x000000014174AFB0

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

struct Object_140722820
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned char n10, n11, n12, n13;   // 0x10
    unsigned int n14, n18;   // 0x14
    unsigned int n1C, n20;   // 0x1C
    unsigned char n24, n25, n26, n27;   // 0x24
    unsigned long long n28;   // 0x28
    unsigned char n30;   // 0x30
    char pad31[0x7];

    Object_140722820()
    {
        pVtbl = g_000000014174AFB0;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        n25 = 0;
        n26 = 0;
        n27 = 0;
        n28 = 0;
        n30 = 0;
        n10 = 0;
        n11 = 0;
        n12 = 0;
        n13 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x0000000140722820
Object_140722820* sub_0000000140722820()
{
    return new (GetAllocator()->Allocate(0x38, 0x10)) Object_140722820;
}
