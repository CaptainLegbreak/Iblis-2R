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

struct Object_1413949C0
{
    Object_1413949C0();   // 0x00000001413949C0
};

// Allocates a 0x70-byte object with 0x10 alignment from the global allocator and constructs it.
// 0x0000000141394B60
void* sub_0000000141394B60()
{
    void* pObject = GetAllocator()->Alloc(0x70, 0x10);
    if (pObject)
        return ((void*)new (pObject) Object_1413949C0());
    return nullptr;
}
