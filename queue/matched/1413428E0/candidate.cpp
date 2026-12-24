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

struct Object_1413426D0
{
    Object_1413426D0();   // 0x00000001413426D0
};

// Allocates a 0x58-byte object from the engine allocator and constructs it.
// 0x00000001413428E0
void* sub_00000001413428E0()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    if (pMemory)
        return ((void*)new (pMemory) Object_1413426D0());
    return nullptr;
}
