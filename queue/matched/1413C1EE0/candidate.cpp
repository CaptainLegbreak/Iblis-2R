// Allocates a 0x68-byte object through the default allocator and constructs it, or returns null when the allocation fails.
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

struct Object_00000001413C1E10
{
    Object_00000001413C1E10();   // 0x00000001413C1E10
};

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

// 0x00000001413C1EE0
void* sub_00000001413C1EE0()
{
    void* pMemory = GetAllocator()->Alloc(0x68, 16);
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_00000001413C1E10());
    }
    return 0;
}
