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

__forceinline void Free_1408CA570(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

void sub_0000000140777760(void* pThis);   // 0x0000000140777760
struct Object_140946800
{
    ~Object_140946800();   // 0x0000000140946860
};

extern const char g_0000000141670588[];   // 0x0000000141670588
extern const char g_00000001416701E8[];   // 0x00000001416701E8
extern const char g_0000000141670118[];   // 0x0000000141670118

// An object with two bases: an interface at the front and an Object_140946800 at 0x08.
struct Object_1408CA570
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x2E0];
    void* pBuffer2F0;                       // 0x2F0
    char unk0x2F8[0x68];
    void* pBuffer360;                       // 0x360
    char unk0x368[8];
    char tSharedArray[0x10];                // 0x370
    Shared_00000001405A5060* pShared;       // 0x380
    char unk0x388[0x20];
    void* pBuffer3A8;                       // 0x3A8
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x00000001408CA570
void sub_00000001408CA570(Object_1408CA570* pThis)
{
    pThis->pVtbl = g_0000000141670588;
    pThis->pBaseVtbl = g_00000001416701E8;
    if (pThis->pBuffer3A8)
    {
        Free_1408CA570(pThis->pBuffer3A8);
        pThis->pBuffer3A8 = 0;
    }
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_1408CA570(pShared);
    }
    sub_0000000140777760(pThis->tSharedArray);
    if (pThis->pBuffer360)
    {
        Free_1408CA570(pThis->pBuffer360);
        pThis->pBuffer360 = 0;
    }
    if (pThis->pBuffer2F0)
    {
        Free_1408CA570(pThis->pBuffer2F0);
        pThis->pBuffer2F0 = 0;
    }
    ((Object_140946800*)&pThis->pBaseVtbl)->~Object_140946800();
    pThis->pVtbl = g_0000000141670118;
}
