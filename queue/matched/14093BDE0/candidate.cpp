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

__forceinline void Free_14093BDE0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880
struct Object_1409B9450
{
    ~Object_1409B9450();   // 0x00000001409B94B0
};

extern const char g_000000014175D3F0[];   // 0x000000014175D3F0
extern const char g_000000014175D190[];   // 0x000000014175D190
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

// An object with two bases: an interface at the front and an Object_1409B9450 at 0x08.
struct Object_14093BDE0
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x2E0];
    void* pBuffer2F0;                       // 0x2F0
    char unk0x2F8[0x68];
    void* pBuffer360;                       // 0x360
    char unk0x368[8];
    char tSharedArray[0x10];                // 0x370
    Shared_0000000140614050* pShared;       // 0x380
    char unk0x388[0x20];
    void* pBuffer3A8;                       // 0x3A8
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x000000014093BDE0
void sub_000000014093BDE0(Object_14093BDE0* pThis)
{
    pThis->pVtbl = g_000000014175D3F0;
    pThis->pBaseVtbl = g_000000014175D190;
    if (pThis->pBuffer3A8)
    {
        Free_14093BDE0(pThis->pBuffer3A8);
        pThis->pBuffer3A8 = 0;
    }
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_14093BDE0(pShared);
    }
    sub_00000001407E8880(pThis->tSharedArray);
    if (pThis->pBuffer360)
    {
        Free_14093BDE0(pThis->pBuffer360);
        pThis->pBuffer360 = 0;
    }
    if (pThis->pBuffer2F0)
    {
        Free_14093BDE0(pThis->pBuffer2F0);
        pThis->pBuffer2F0 = 0;
    }
    ((Object_1409B9450*)&pThis->pBaseVtbl)->~Object_1409B9450();
    pThis->pVtbl = g_000000014175CFD0;
}
