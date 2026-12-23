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

struct Object_141518620;
struct Object_141518510
{
    Object_141518510();   // 0x0000000141518510
};

struct Owner_1414EE090
{
    char _unk0x00[0x30];
    unsigned int dwFlags;                   // 0x30
    char _unk0x34[0x5C];
    Object_141518620* pObject;              // 0x90
};

// Sets flag 0x1000, creates the 0x70-byte object at +0x90 when there is none yet, and returns it.
// 0x00000001414EE090
Object_141518620* sub_00000001414EE090(Owner_1414EE090* pOwner)
{
    pOwner->dwFlags |= 0x1000;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x70, 0x10);
        pOwner->pObject = pMemory ? ((Object_141518620*)new (pMemory) Object_141518510()) : nullptr;
    }
    return pOwner->pObject;
}
