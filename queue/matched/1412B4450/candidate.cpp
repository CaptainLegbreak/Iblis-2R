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

struct Object_141483770
{
    Object_141483770();   // 0x0000000141483770
};

struct Message_1412B4450
{
    char pad00[0x30];
    unsigned int nHasBits;                    // 0x30
    char pad34[0x50 - 0x34];
    void* pChild;      // 0x50
};

// Marks the child field present and creates it on first use.
// 0x00000001412B4450
void* sub_00000001412B4450(Message_1412B4450* pThis)
{
    pThis->nHasBits |= 8;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x90, 0x10);
        pThis->pChild = pMemory ? ((void*)new (pMemory) Object_141483770()) : nullptr;
    }
    return pThis->pChild;
}
