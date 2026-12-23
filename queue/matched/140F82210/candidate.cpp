extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct D2Shared140F82210Strc
{
    char pad0x00[0x78];
    volatile long nRefCount;            // 0x78
};

struct D2Object140F82210Strc
{
    char pad0x00[0x60];
    D2Shared140F82210Strc* pShared;     // 0x60
    void* p68;                          // 0x68
};

struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// 0x0000000140F82210
void sub_0000000140F82210(D2Object140F82210Strc* pObject)
{
    if (pObject->pShared)
    {
        _InterlockedExchangeAdd(&pObject->pShared->nRefCount, -1);
    }
    pObject->pShared = nullptr;
    pObject->p68 = nullptr;
    sub_0000000140F0A5F0((Object_140F0A5F0*)pObject);
}
