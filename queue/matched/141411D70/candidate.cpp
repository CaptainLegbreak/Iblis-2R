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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_141411D70;
struct Object_141411B60
{
    Object_141411B60();   // 0x0000000141411B60
};

// Allocates a 0x58-byte object through the default allocator and constructs it.
// 0x0000000141411D70
Object_141411D70* sub_0000000141411D70()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    if (pMemory != nullptr)
    {
        return ((Object_141411D70*)new (pMemory) Object_141411B60());
    }
    return nullptr;
}
