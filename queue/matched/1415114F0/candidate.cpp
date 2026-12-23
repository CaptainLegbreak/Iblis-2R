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

struct Object_141515C00;
struct Object_141515980
{
    Object_141515980();   // 0x0000000141515980
};

struct Owner_1415114F0
{
    char _unk0x00[0x30];
    unsigned int dwFlags;                   // 0x30
    char _unk0x34[0x54];
    Object_141515C00* pObject;              // 0x88
};

// Sets flag 0x800, creates the 0x60-byte object at +0x88 when there is none yet, and returns it.
// 0x00000001415114F0
Object_141515C00* sub_00000001415114F0(Owner_1415114F0* pOwner)
{
    pOwner->dwFlags |= 0x800;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x60, 0x10);
        pOwner->pObject = pMemory ? ((Object_141515C00*)new (pMemory) Object_141515980()) : nullptr;
    }
    return pOwner->pObject;
}
