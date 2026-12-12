extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

struct LockedObject
{
    char unk0x00[0x28];
    void* volatile pLock;                   // 0x28: holds its own address while taken
};

// 0x00000001407C1790
unsigned long long sub_00000001407C1790(LockedObject* pObject, const unsigned long long* pEntry)
{
    void* volatile* pLock = &pObject->pLock;
    while (_InterlockedExchangePointer(pLock, (void*)pLock))
    {
        do
        {
            _mm_pause();
        }
        while (*pLock);
    }

    unsigned long long nValue = 0;
    if (pEntry)
        nValue = pEntry[-1] & ~3ull;
    *pLock = nullptr;
    return nValue;
}
