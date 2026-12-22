extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FB6A80
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

extern const char g_00000001417B8F90[];   // 0x00000001417B8F90
extern const char g_00000001417560E8[];   // 0x00000001417560E8

void ReleaseShared_140FB6A80(Shared_140FB6A80* pShared, long nMinusOne);
static inline void ReleaseShared_140FB6A80Body(Shared_140FB6A80* pShared, long nMinusOne)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, nMinusOne) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Object_140FB6A80
{
    const void* volatile pVtbl;             // 0x00
    char pad08[0x48];
    Shared_140FB6A80* pAt50;                 // 0x50
    Shared_140FB6A80* pAt58;                 // 0x58
    char pad60[0x08];
    Shared_140FB6A80* volatile pAt68;        // 0x68
};

// Non-deleting destructor partner: releases the shared references at 0x68, 0x58 and 0x50, installs the base
// vtable and runs the base destructor at 0x18.
// 0x0000000140FB6A80
void sub_0000000140FB6A80(Object_140FB6A80* pThis)
{
    long nMinusOne = -1;
    pThis->pVtbl = g_00000001417B8F90;
    ReleaseShared_140FB6A80Body(pThis->pAt68, nMinusOne);
    ReleaseShared_140FB6A80Body(pThis->pAt58, nMinusOne);
    ReleaseShared_140FB6A80Body(pThis->pAt50, nMinusOne);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(reinterpret_cast<char*>(pThis) + 0x18);
}
