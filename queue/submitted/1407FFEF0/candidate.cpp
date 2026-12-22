extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407E8880(void* pString);   // 0x00000001407E8880
extern const char g_0000000141756A00[];   // 0x0000000141756A00
extern const char g_0000000141756290[];   // 0x0000000141756290

__forceinline void Free_1407FFEF0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}
struct Shared_1407FFEF0
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            Free_1407FFEF0(this);
        }
    }
};
struct Object_1407FFEF0
{
    const void* pVtbl;                      // 0x00
    void* aName[2];                         // 0x08
    void* aPath[2];                         // 0x18
    void* aText[2];                         // 0x28
    Shared_1407FFEF0* pShared;              // 0x38
    void* p40;                              // 0x40
    void* pData;                            // 0x48
};
// 0x00000001407FFEF0
void sub_00000001407FFEF0(Object_1407FFEF0* pThis)
{
    pThis->pVtbl = g_0000000141756A00;
    if (pThis->pData)
    {
        Free_1407FFEF0(pThis->pData);
        pThis->pData = 0;
    }
    if (pThis->pShared)
        pThis->pShared->Release();
    sub_00000001407E8880(&pThis->aText);
    sub_00000001407E8880(&pThis->aPath);
    sub_00000001407E8880(&pThis->aName);
    pThis->pVtbl = g_0000000141756290;
}
