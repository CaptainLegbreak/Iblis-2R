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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141810100[];   // 0x0000000141810100

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_14141D410
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned int nHasBits;   // 0x10
    int nCachedSize;   // 0x14
    int n18;   // 0x18
    char pad1C[0x28 - 0x1C];
    unsigned int aOneofCase[1];   // 0x28

    Object_14141D410()
    {
        pVtbl = (char*)g_0000000141810100;
        n08 = 0;
        nCachedSize = 0;
        n18 = 0;
        memset(&nHasBits, 0, sizeof(nHasBits));
        aOneofCase[0] = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.
// 0x000000014141D410
Object_14141D410* sub_000000014141D410()
{
    return new (GetAllocator()->Allocate(0x30, 0x10)) Object_14141D410;
}
