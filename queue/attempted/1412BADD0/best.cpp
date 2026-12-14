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
extern void* g_00000001417F4EA0[];   // 0x00000001417F4EA0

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

struct Object_1412BADD0
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned long long n18;   // 0x18
    unsigned long long n20;   // 0x20
    unsigned int n28;   // 0x28
    char pad2C[0x4];
    unsigned char n30, n31, n32, n33;   // 0x30
    char pad34[0x4];

    Object_1412BADD0()
    {
        pVtbl = g_00000001417F4EA0;
        n08 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n10 = 0;
        n30 = 1;
        n31 = 0;
        n32 = 0;
        n33 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x00000001412BADD0
Object_1412BADD0* sub_00000001412BADD0()
{
    return new (GetAllocator()->Allocate(0x38, 0x10)) Object_1412BADD0;
}
