extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_0000000140777760(void* pString);   // 0x0000000140777760
extern const char g_00000001416698D8[];   // 0x00000001416698D8
extern const char g_0000000141669168[];   // 0x0000000141669168

__forceinline void Free_14078EDD0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
struct Shared_14078EDD0
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            Free_14078EDD0(this);
        }
    }
};
struct Object_14078EDD0
{
    const void* pVtbl;                      // 0x00
    void* aName[2];                         // 0x08
    void* aPath[2];                         // 0x18
    void* aText[2];                         // 0x28
    Shared_14078EDD0* pShared;              // 0x38
    void* p40;                              // 0x40
    void* pData;                            // 0x48
};
// 0x000000014078EDD0
void sub_000000014078EDD0(Object_14078EDD0* pThis)
{
    pThis->pVtbl = g_00000001416698D8;
    if (pThis->pData)
    {
        Free_14078EDD0(pThis->pData);
        pThis->pData = 0;
    }
    if (pThis->pShared)
        pThis->pShared->Release();
    sub_0000000140777760(&pThis->aText);
    sub_0000000140777760(&pThis->aPath);
    sub_0000000140777760(&pThis->aName);
    pThis->pVtbl = g_0000000141669168;
}
