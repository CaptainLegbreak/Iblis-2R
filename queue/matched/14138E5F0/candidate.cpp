#include <cstring>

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
extern const char g_0000000141723370[];   // 0x0000000141723370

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

struct Object_14138E5F0
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned int nHasBits;   // 0x10
    int nCachedSize;   // 0x14
    int n18;   // 0x18
    char pad1C[0x28 - 0x1C];
    unsigned int aOneofCase[1];   // 0x28

    Object_14138E5F0()
    {
        pVtbl = (char*)g_0000000141723370;
        n08 = 0;
        nCachedSize = 0;
        n18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        aOneofCase[0] = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x000000014138E5F0
Object_14138E5F0* sub_000000014138E5F0()
{
    return new (GetAllocator()->Allocate(0x30, 0x10)) Object_14138E5F0;
}
