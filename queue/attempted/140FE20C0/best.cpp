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

// A reference-counted object that deletes itself on its last release.
struct Counted_140FE20C0
{
    virtual void Slot0();
    virtual void DeleteThis();
    long volatile nRefs;   // 0x08
};

struct CountedRef_140FE20C0
{
    Counted_140FE20C0* p;

    ~CountedRef_140FE20C0()
    {
        Counted_140FE20C0* pCounted = p;
        if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefs, -1) == 1)
            pCounted->DeleteThis();
    }
};

// A reference-counted object that is destroyed and then freed through the free hook.
struct Shared_140FE20C0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SharedRef_140FE20C0
{
    Shared_140FE20C0* p;

    ~SharedRef_140FE20C0()
    {
        Shared_140FE20C0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

extern const char g_00000001417BA1A0[];   // 0x00000001417BA1A0

struct Object_140FE20C0
{
    const void* pVtbl;                  // 0x00
    char a08[0x18];
    CountedRef_140FE20C0 tFirst;        // 0x20
    char a28[8];
    SharedRef_140FE20C0 tSecond;        // 0x30
    char a38[8];
    CountedRef_140FE20C0 tThird;        // 0x40
};

// Scalar deleting destructor: releases the three references (last member first), then frees the object when bit 0
// of the flags is set.
// 0x0000000140FE20C0
Object_140FE20C0* sub_0000000140FE20C0(Object_140FE20C0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417BA1A0;
    pThis->tThird.~CountedRef_140FE20C0();
    pThis->tSecond.~SharedRef_140FE20C0();
    pThis->tFirst.~CountedRef_140FE20C0();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
