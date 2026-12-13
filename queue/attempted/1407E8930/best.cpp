extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_1407E8930)(void* pMemory, int nFlags);
extern Free_1407E8930 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_1407E8930
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Object_1407E8930
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];              // 0x18
    Shared_1407E8930* pShared;              // 0x50
};

extern const char g_0000000141755E30[];   // 0x0000000141755E30
extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

// Destructor: releases the shared object at +0x50 (destroying and freeing it on the last reference), drops to the
// base vtable and destroys the base part at +0x18.
// 0x00000001407E8930
void sub_00000001407E8930(Object_1407E8930* pThis)
{
    pThis->pVtbl = g_0000000141755E30;
    Shared_1407E8930* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->tBase18);
}
