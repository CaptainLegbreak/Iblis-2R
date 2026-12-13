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

struct Object_14074D5A0
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned char n10, n11, n12, n13;   // 0x10
    unsigned int n14, n18;   // 0x14
    unsigned int n1C, n20;   // 0x1C
    unsigned int n24, n28;   // 0x24
    unsigned int n2C, n30;   // 0x2C
    unsigned int n34, n38;   // 0x34
    unsigned char n3C, n3D, n3E, n3F;   // 0x3C
    unsigned long long n40;   // 0x40
    unsigned long long n48;   // 0x48
    unsigned long long n50;   // 0x50
    unsigned long long n58;   // 0x58
    unsigned long long n60;   // 0x60
    unsigned long long n68;   // 0x68
    unsigned long long n70;   // 0x70
    unsigned char n78, n79, n7A, n7B;   // 0x78
    char pad7C[0x4];

    Object_14074D5A0()
    {
        pVtbl = g_0000000141750688;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        n3C = 0;
        n3D = 0;
        n3E = 0;
        n3F = 0;
        n2C = 0;
        n30 = 0;
        n34 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
        n58 = 0;
        n60 = 0;
        n68 = 0;
        n70 = 0;
        n78 = 0;
        n79 = 0;
        n7A = 0;
        n7B = 0;
        n10 = 0;
        n11 = 0;
        n12 = 0;
        n13 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x000000014074D5A0
Object_14074D5A0* sub_000000014074D5A0()
{
    return new (GetAllocator()->Allocate(0x80, 0x10)) Object_14074D5A0;
}
