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

struct Object_14151B2F0;
struct Object_14151B160
{
    Object_14151B160();   // 0x000000014151B160
};

// Allocates a 0x70-byte object through the default allocator and constructs it.
// 0x000000014151B2F0
Object_14151B2F0* sub_000000014151B2F0()
{
    void* pMemory = GetAllocator()->Alloc(0x70, 0x10);
    if (pMemory != nullptr)
    {
        return ((Object_14151B2F0*)new (pMemory) Object_14151B160());
    }
    return nullptr;
}
