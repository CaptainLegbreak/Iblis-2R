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

struct Object_1411A45F0
{
    Object_1411A45F0();   // 0x00000001411A45F0
};

struct Owner_141199E60
{
    char _unk0x00[0x88];
    void* pValue;                                    // +0x88
    int nValueCase;                                  // +0x90
};

// Mutable getter for oneof case 110: switches the oneof to it and allocates the 0x58-byte message the first time.
// 0x0000000141199E60
void* sub_0000000141199E60(Owner_141199E60* pOwner)
{
    if (pOwner->nValueCase != 110)
    {
        pOwner->nValueCase = 110;
        void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
        pOwner->pValue = pMemory ? ((void*)new (pMemory) Object_1411A45F0()) : nullptr;
    }
    return pOwner->pValue;
}
