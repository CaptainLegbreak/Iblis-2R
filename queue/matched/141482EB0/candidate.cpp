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

struct Object_1414875C0;
struct Object_141487340
{
    Object_141487340();   // 0x0000000141487340
};

struct Owner_141482EB0
{
    char _unk0x00[0x30];
    unsigned int dwFlags;                   // 0x30
    char _unk0x34[0x54];
    Object_1414875C0* pObject;              // 0x88
};

// Sets flag 0x800, creates the 0x60-byte object at +0x88 when there is none yet, and returns it.
// 0x0000000141482EB0
Object_1414875C0* sub_0000000141482EB0(Owner_141482EB0* pOwner)
{
    pOwner->dwFlags |= 0x800;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x60, 0x10);
        pOwner->pObject = pMemory ? ((Object_1414875C0*)new (pMemory) Object_141487340()) : nullptr;
    }
    return pOwner->pObject;
}
