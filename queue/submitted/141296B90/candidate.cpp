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
extern void* g_00000001417EF448[];   // 0x00000001417EF448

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

struct Object_141296B90
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    bool b18;   // 0x18
    bool b19;   // 0x19

    Object_141296B90()
    {
        pVtbl = g_00000001417EF448;
        n08 = 0;
        n10 = 0;
        b18 = false;
        b19 = false;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates and constructs the object on the default allocator; null when the allocation fails.
// 0x0000000141296B90
Object_141296B90* sub_0000000141296B90()
{
    return new (GetAllocator()->Allocate(0x20, 0x10)) Object_141296B90;
}
