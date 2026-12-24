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

struct Object_14111FF30
{
    Object_14111FF30();   // 0x000000014111FF30
};

struct Holder_141115830
{
    char pad00[0x50];
    void* pObject;          // +0x50
    int nState;             // +0x58
};

// Creates the 0x58-byte object the first time it is asked for and caches it.
// 0x0000000141115830
void* sub_0000000141115830(Holder_141115830* pThis)
{
    if (pThis->nState != 0x6E)
    {
        pThis->nState = 0x6E;
        void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
        void* pObject = pMemory ? ((void*)new (pMemory) Object_14111FF30()) : pMemory;
        pThis->pObject = pObject;
        return pObject;
    }
    return pThis->pObject;
}
