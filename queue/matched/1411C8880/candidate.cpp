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
extern char g_00000001416F82D8[];   // 0x00000001416F82D8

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

struct Object_1411C8880
{
    const void* pVtbl;
    unsigned int n08a, n08b;   // 0x08 (cleared as two dwords: with qword stores MSVC stores immediates and the null path loses xor ecx,ecx)
    unsigned int n10a, n10b;   // 0x10
    char pad18[0x8];   // 0x18, not set by the constructor
    unsigned char n20, n21, n22, n23;
    char pad24[0x4];
    Object_1411C8880()
    {
        pVtbl = g_00000001416F82D8;
        n08a = 0; n08b = 0; n10a = 0; n10b = 0;
        n20 = 0; n21 = 0; n22 = 0; n23 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x00000001411C8880
Object_1411C8880* sub_00000001411C8880()
{
    return new (GetAllocator()->Allocate(0x28, 0x10)) Object_1411C8880;
}
