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

__forceinline void Free_140937710(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_14093CB20;
void sub_000000014093CB20(Object_14093CB20* pObject);   // 0x000000014093CB20
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880
struct Object_1409C94B0;
void sub_00000001409C94B0(Object_1409C94B0* pThis);   // 0x00000001409C94B0

extern const char g_000000014175CE28[];   // 0x000000014175CE28
extern const char g_000000014175D088[];   // 0x000000014175D088
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

// An object with two bases: an interface at the front and an Object_1409C94B0 at 0x08.
struct Object_140937710
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x1F0];
    void* pBuffer200;                       // 0x200
    char unk0x208[0x68];
    void* pBuffer270;                       // 0x270
    char unk0x278[8];
    char tSharedArray[0x10];                // 0x280
    Shared_0000000140614050* pShared;       // 0x290
    char unk0x298[0x10];
    char tInput[0x48];                      // 0x2A8
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x0000000140937710
void sub_0000000140937710(Object_140937710* pThis)
{
    pThis->pVtbl = g_000000014175CE28;
    pThis->pBaseVtbl = g_000000014175D088;
    sub_000000014093CB20((Object_14093CB20*)pThis->tInput);
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_140937710(pShared);
    }
    sub_00000001407E8880(pThis->tSharedArray);
    if (pThis->pBuffer270)
    {
        Free_140937710(pThis->pBuffer270);
        pThis->pBuffer270 = 0;
    }
    if (pThis->pBuffer200)
    {
        Free_140937710(pThis->pBuffer200);
        pThis->pBuffer200 = 0;
    }
    sub_00000001409C94B0((Object_1409C94B0*)&pThis->pBaseVtbl);
    pThis->pVtbl = g_000000014175CFD0;
}
