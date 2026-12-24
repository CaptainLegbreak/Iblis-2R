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

struct Object_1414875C0;
struct Object_141487340
{
    Object_141487340();   // 0x0000000141487340
};

// Allocates a 0x60-byte object through the default allocator and constructs it.
// 0x00000001414875C0
Object_1414875C0* sub_00000001414875C0()
{
    void* pMemory = GetAllocator()->Alloc(0x60, 0x10);
    if (pMemory != nullptr)
    {
        return ((Object_1414875C0*)new (pMemory) Object_141487340());
    }
    return nullptr;
}
