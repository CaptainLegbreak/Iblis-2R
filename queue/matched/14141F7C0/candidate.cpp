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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Message_14141F670
{
    Message_14141F670();   // 0x000000014141F670
};

// Allocates a 0x98-byte object from the engine allocator and constructs it.
// 0x000000014141F7C0
void* sub_000000014141F7C0()
{
    void* pMemory = GetAllocator()->Alloc(0x98, 0x10);
    if (pMemory)
        return ((void*)new (pMemory) Message_14141F670());
    return nullptr;
}
