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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417AFD18[];   // 0x00000001417AFD18
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nUnused);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nUnused);   // 0x00000001407E3030
// iblis: differs this unit's own view of the types; same registers and sizes
inline void FreeMemory_140F15610(void*& pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
    pMemory = nullptr;
}
struct Shared_140F15610
{
    virtual void Destroy(int nFlags);
    volatile long nUses;                    // 0x08
};

struct Object_140F15610
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    Shared_140F15610* pShared;            // 0x18
    void* p20;                              // 0x20
    void* pMemory;                          // 0x28
};

// 0x0000000140F15610
Object_140F15610* sub_0000000140F15610(Object_140F15610* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417AFD18;
    if (pObject->pMemory)
        FreeMemory_140F15610(pObject->pMemory);
    Shared_140F15610* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nUses, -1) == 1)
    {
        pShared->Destroy(0);
        void* pBlock = pShared;
        FreeMemory_140F15610(pBlock);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
