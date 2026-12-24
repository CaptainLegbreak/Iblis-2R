// Scalar deleting destructor: gives its memory back and lets go of the shared object.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416C2718[];   // 0x00000001416C2718
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nUnused);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nUnused);   // 0x0000000140771F10
// iblis: differs this unit's own view of the types; same registers and sizes
inline void FreeMemory_140E912E0(void*& pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
    pMemory = nullptr;
}
struct Shared_140E912E0
{
    virtual void Destroy(int nFlags);
    volatile long nUses;                    // 0x08
};

struct Object_140E912E0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    Shared_140E912E0* pShared;            // 0x18
    void* p20;                              // 0x20
    void* pMemory;                          // 0x28
};

// 0x0000000140E912E0
Object_140E912E0* sub_0000000140E912E0(Object_140E912E0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416C2718;
    if (pObject->pMemory)
        FreeMemory_140E912E0(pObject->pMemory);
    Shared_140E912E0* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nUses, -1) == 1)
    {
        pShared->Destroy(0);
        void* pBlock = pShared;
        FreeMemory_140E912E0(pBlock);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
