#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

struct Object_1411458C0
{
    Object_1411458C0();   // 0x00000001411458C0
};

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// Allocates a 0x70 byte object through the default allocator and constructs it.
// 0x0000000141145D60
void* sub_0000000141145D60()
{
    void* pMemory = GetAllocator()->Alloc(0x70, 16);
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_1411458C0());
    }

    return 0;
}
