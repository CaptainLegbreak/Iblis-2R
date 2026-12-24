extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_1408C5EA0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_1408CB2B0;
void sub_00000001408CB2B0(Object_1408CB2B0* pObject);   // 0x00000001408CB2B0
void sub_0000000140777760(void* pThis);   // 0x0000000140777760
struct Object_1409568A0;
void sub_00000001409568A0(Object_1409568A0* pThis);   // 0x00000001409568A0

extern const char g_000000014166FE80[];   // 0x000000014166FE80
extern const char g_0000000141670088[];   // 0x0000000141670088
extern const char g_0000000141670118[];   // 0x0000000141670118

// An object with two bases: an interface at the front and an Object_1409568A0 at 0x08.
struct Object_1408C5EA0
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x1F0];
    void* pBuffer200;                       // 0x200
    char unk0x208[0x68];
    void* pBuffer270;                       // 0x270
    char unk0x278[8];
    char tSharedArray[0x10];                // 0x280
    Shared_00000001405A5060* pShared;       // 0x290
    char unk0x298[0x10];
    char tInput[0x48];                      // 0x2A8
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x00000001408C5EA0
void sub_00000001408C5EA0(Object_1408C5EA0* pThis)
{
    pThis->pVtbl = g_000000014166FE80;
    pThis->pBaseVtbl = g_0000000141670088;
    sub_00000001408CB2B0((Object_1408CB2B0*)pThis->tInput);
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_1408C5EA0(pShared);
    }
    sub_0000000140777760(pThis->tSharedArray);
    if (pThis->pBuffer270)
    {
        Free_1408C5EA0(pThis->pBuffer270);
        pThis->pBuffer270 = 0;
    }
    if (pThis->pBuffer200)
    {
        Free_1408C5EA0(pThis->pBuffer200);
        pThis->pBuffer200 = 0;
    }
    sub_00000001409568A0((Object_1409568A0*)&pThis->pBaseVtbl);
    pThis->pVtbl = g_0000000141670118;
}
