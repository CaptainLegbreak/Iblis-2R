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
extern char g_00000001417492A0[];   // 0x00000001417492A0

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

struct Object_140715210
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned long long n18;   // 0x18
    unsigned long long n20;   // 0x20
    unsigned long long n28;   // 0x28
    unsigned long long n30;   // 0x30
    unsigned long long n38;   // 0x38
    unsigned long long n40;   // 0x40
    unsigned long long n48;   // 0x48
    unsigned long long n50;   // 0x50
    unsigned long long n58;   // 0x58
    unsigned long long n60;   // 0x60
    unsigned long long n68;   // 0x68
    unsigned long long n70;   // 0x70
    unsigned char n78[8];   // 0x78

    Object_140715210()
    {
        pVtbl = g_00000001417492A0;
        n08 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
        n58 = 0;
        n60 = 0;
        n68 = 0;
        n70 = 0;
        for (int i = 0; i < 8; ++i)
            n78[i] = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x0000000140715210
Object_140715210* sub_0000000140715210()
{
    return new (GetAllocator()->Allocate(0x80, 0x10)) Object_140715210;
}
