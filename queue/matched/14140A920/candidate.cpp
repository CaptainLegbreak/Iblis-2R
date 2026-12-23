#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

struct Object_14140A7E0
{
    Object_14140A7E0();   // 0x000000014140A7E0
};

// Allocates a 0x58-byte object (16-byte aligned) and constructs it.
// 0x000000014140A920
void* sub_000000014140A920()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    if (pMemory)
        return ((void*)new (pMemory) Object_14140A7E0());
    return nullptr;
}
