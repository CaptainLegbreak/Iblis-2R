extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Releasable_140F72CD0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

void sub_00000001407ECCF0(void* pThis);   // 0x00000001407ECCF0

extern const char g_00000001417B17E8[];   // 0x00000001417B17E8
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void ReleaseShared_140F72CD0(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Object_140F72CD0
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x018 - 0x008];
    char aBase18[0x050 - 0x018];                // 0x018
    Shared_0000000140614050* pFirst;            // 0x050
    Releasable_140F72CD0* pRef;                 // 0x058
    Shared_0000000140614050* volatile pLast;    // 0x060, volatile keeps the vtable store ahead of the member release
};

// Destructor: releases the shared members at 0x60, 0x58 and 0x50, resets the vtable and runs the base destructor.
// 0x0000000140F72CD0
void sub_0000000140F72CD0(Object_140F72CD0* pThis)
{
    pThis->pVtbl = (void**)g_00000001417B17E8;
    ReleaseShared_140F72CD0(pThis->pLast);
    Releasable_140F72CD0* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    ReleaseShared_140F72CD0(pThis->pFirst);
    pThis->pVtbl = (void**)((char*)g_00000001417560E8);
    sub_00000001407ECCF0(pThis->aBase18);
}
