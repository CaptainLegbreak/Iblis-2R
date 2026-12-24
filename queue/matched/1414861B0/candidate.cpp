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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_141485F60
{
    Object_141485F60();   // 0x0000000141485F60
};

// Allocates a 0x60-byte object through the global allocator and constructs it.
// 0x00000001414861B0
void* sub_00000001414861B0()
{
    void* pMemory = GetAllocator()->Alloc(0x60, 16);
    if (pMemory)
        return ((void*)new (pMemory) Object_141485F60());
    return nullptr;
}
