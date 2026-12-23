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

struct Object_1415145A0
{
    Object_1415145A0();   // 0x00000001415145A0
};

struct Message_14133AE90
{
    char pad00[0x30];
    unsigned int nHasBits;                    // 0x30
    char pad34[0x38 - 0x34];
    void* pChild;      // 0x38
};

// Marks the child field present and creates it on first use.
// 0x000000014133AE90
void* sub_000000014133AE90(Message_14133AE90* pThis)
{
    pThis->nHasBits |= 1;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x60, 0x10);
        pThis->pChild = pMemory ? ((void*)new (pMemory) Object_1415145A0()) : nullptr;
    }
    return pThis->pChild;
}
