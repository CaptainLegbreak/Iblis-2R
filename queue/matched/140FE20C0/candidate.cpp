// Scalar deleting destructor: lets go of the three shared objects.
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

extern const char g_00000001417BA1A0[];   // 0x00000001417BA1A0
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nUnused);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nUnused);   // 0x00000001407E3030
// iblis: differs this unit's own view of the types; same registers and sizes
inline void FreeMemory_140FE20C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}
struct Counted_140FE20C0
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
            DeleteThis();
    }
};
struct Shared_140FE20C0
{
    virtual void Destroy(int nFlags);
    volatile long nUses;                    // 0x08

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy(0);
            FreeMemory_140FE20C0(this);
        }
    }
};

struct Object_140FE20C0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18];
    Counted_140FE20C0* pFirst;            // 0x20
    char unk0x28[8];
    Shared_140FE20C0* pSecond;            // 0x30
    char unk0x38[8];
    Counted_140FE20C0* pThird;            // 0x40
};

// 0x0000000140FE20C0
Object_140FE20C0* sub_0000000140FE20C0(Object_140FE20C0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BA1A0;
    if (pObject->pThird)
        pObject->pThird->Release();
    if (pObject->pSecond)
        pObject->pSecond->Release();
    if (pObject->pFirst)
        pObject->pFirst->Release();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
