extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_1407EF7D0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

extern const char g_0000000141756120[];   // 0x0000000141756120
struct Owner_1407EF660;
void sub_00000001407EF660(Owner_1407EF660* pMember);   // 0x00000001407EF660
void sub_00000001407EF710(void* pThis);   // 0x00000001407EF710

struct Object_1407EF7D0
{
    const void* pVtbl;                      // 0x00
    char a08[0x18];
    Shared_1407EF7D0* pShared;              // 0x20
    char a28[8];
    char a30[1];                            // 0x30
};

// Scalar deleting destructor: destroys the member at 0x30, drops the shared reference, runs the base destructor,
// then frees the object when bit 0 of the flags is set.
// 0x00000001407EF7D0
Object_1407EF7D0* sub_00000001407EF7D0(Object_1407EF7D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141756120;
    sub_00000001407EF660(reinterpret_cast<Owner_1407EF660*>(pThis->a30));
    Shared_1407EF7D0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    sub_00000001407EF710(pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
