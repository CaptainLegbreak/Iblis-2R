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
extern const char g_00000001417A3F88[];   // 0x00000001417A3F88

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

struct Object_140D6A1A0
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned long long n18;   // 0x18
    unsigned long long n20;   // 0x20
    unsigned long long n28;   // 0x28
    unsigned long long n30;   // 0x30
    unsigned int n38;   // 0x38
    unsigned long long n40;   // 0x40
    unsigned long long n48;   // 0x48
    unsigned long long n50;   // 0x50
    unsigned long long n58;   // 0x58

    Object_140D6A1A0()
    {
        pVtbl = g_00000001417A3F88;
        n08 = 0;
        n28 = 0;
        n30 = 0;
        n38 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
        n58 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Member of the alloc-and-construct family: placement new on the default allocator.
// 0x0000000140D6A1A0
Object_140D6A1A0* sub_0000000140D6A1A0()
{
    return new (GetAllocator()->Allocate(0x60, 0x10)) Object_140D6A1A0;
}
