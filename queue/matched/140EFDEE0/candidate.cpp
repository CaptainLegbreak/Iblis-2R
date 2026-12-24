extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct D2Shared140F82210Strc
{
    char pad0x00[0x78];
    volatile long nRefCount;            // 0x78
};

struct D2Object140EFDEE0Strc
{
    char pad0x00[0x60];
    D2Shared140F82210Strc* pShared;     // 0x60
    void* p68;                          // 0x68
};

struct Object_140E862C0;
void sub_0000000140E862C0(Object_140E862C0* pThis);   // 0x0000000140E862C0

// 0x0000000140EFDEE0
void sub_0000000140EFDEE0(D2Object140EFDEE0Strc* pObject)
{
    if (pObject->pShared)
    {
        _InterlockedExchangeAdd(&pObject->pShared->nRefCount, -1);
    }
    pObject->pShared = nullptr;
    pObject->p68 = nullptr;
    sub_0000000140E862C0((Object_140E862C0*)pObject);
}
