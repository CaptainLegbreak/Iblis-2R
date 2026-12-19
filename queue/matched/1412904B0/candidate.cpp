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
extern char g_00000001417EEFC0[];   // 0x00000001417EEFC0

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

struct Object_1412904B0
{
    const void* pVtbl;   // 0x00
    unsigned int n08, n0C;   // 0x08
    unsigned int n10, n14;   // 0x10
    char pad18[0x8];
    unsigned char n20, n21, n22, n23;   // 0x20
    char pad24[0x4];

    Object_1412904B0()
    {
        pVtbl = g_00000001417EEFC0;
        n08 = 0;
        n0C = 0;
        n10 = 0;
        n14 = 0;
        n20 = 0;
        n21 = 0;
        n22 = 0;
        n23 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x00000001412904B0
Object_1412904B0* sub_00000001412904B0()
{
    return new (GetAllocator()->Allocate(0x28, 0x10)) Object_1412904B0;
}
