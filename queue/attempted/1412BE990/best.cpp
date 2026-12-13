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
extern char g_00000001417F5598[];   // 0x00000001417F5598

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

struct Object_1412BE990
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned short n18;   // 0x18
    unsigned char n1A;   // 0x1A
    char pad1B[0x5];
    Object_1412BE990()
    {
        pVtbl = g_00000001417F5598;
        n08 = 0;
        n10 = 0;
        n18 = 0;
        n1A = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Member of the alloc-and-construct null-return family: placement new on the default allocator.
// 0x00000001412BE990
Object_1412BE990* sub_00000001412BE990()
{
    return new (GetAllocator()->Allocate(0x20, 0x10)) Object_1412BE990;
}
