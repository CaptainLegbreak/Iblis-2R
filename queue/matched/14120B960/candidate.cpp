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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_0000000141701990[];   // 0x0000000141701990

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_14120B960
{
    const void* pVtbl;   // 0x00
    unsigned int n08, n0C;   // 0x08
    unsigned int n10, n14;   // 0x10
    char pad18[0x8];
    unsigned char n20, n21, n22, n23;   // 0x20
    char pad24[0x4];

    Object_14120B960()
    {
        pVtbl = (char*)g_0000000141701990;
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
// 0x000000014120B960
Object_14120B960* sub_000000014120B960()
{
    return new (GetAllocator()->Allocate(0x28, 0x10)) Object_14120B960;
}
