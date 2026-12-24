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

struct Object_141489FE0;
struct Object_141489ED0
{
    Object_141489ED0();   // 0x0000000141489ED0
};

struct Owner_14145FA60
{
    char _unk0x00[0x30];
    unsigned int dwFlags;                   // 0x30
    char _unk0x34[0x5C];
    Object_141489FE0* pObject;              // 0x90
};

// Sets flag 0x1000, creates the 0x70-byte object at +0x90 when there is none yet, and returns it.
// 0x000000014145FA60
Object_141489FE0* sub_000000014145FA60(Owner_14145FA60* pOwner)
{
    pOwner->dwFlags |= 0x1000;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x70, 0x10);
        pOwner->pObject = pMemory ? ((Object_141489FE0*)new (pMemory) Object_141489ED0()) : nullptr;
    }
    return pOwner->pObject;
}
