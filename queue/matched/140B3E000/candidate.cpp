extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long long _InterlockedCompareExchange64(long long volatile* pDestination, long long nExchange, long long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void _mm_pause();
#pragma intrinsic(_InterlockedCompareExchange64, _InterlockedExchangeAdd, _mm_pause)

struct Object_140B3E000
{
    virtual void Unknown00();
    virtual void Destroy();                 // +0x08
    volatile long nRefs;                    // 0x08
    char unk0x0C[0x38 - 0x0C];
    volatile long long nOwner;              // 0x38 (owning thread id + 1, 0 when free)
};

// Stores nDesired when the value is nExpected; otherwise puts the value found in nExpected.
inline bool CompareExchange_140B3E000(long long volatile* pValue, long long& nExpected, long long nDesired)
{
    long long nPrevious = _InterlockedCompareExchange64(pValue, nDesired, nExpected);
    if (nPrevious == nExpected)
        return true;
    nExpected = nPrevious;
    return false;
}

void sub_0000000140B3E0C0(Object_140B3E000* pObject);   // 0x0000000140B3E0C0

// Runs the object's update under its recursive lock (entered unless this thread already holds it), holding a
// reference for the duration.
// 0x0000000140B3E000
void sub_0000000140B3E000(Object_140B3E000* pObject)
{
    long long volatile* pLock = &pObject->nOwner;
    long long nOwner = (unsigned long long)GetCurrentThreadId() + 1;
    long long nExpected = 0;
    if (!CompareExchange_140B3E000(pLock, nExpected, nOwner))
    {
        if (nExpected == nOwner)
        {
            pLock = nullptr;
        }
        else
        {
            int nSpins = 1000;
            for (;;)
            {
                nExpected = 0;
                if (CompareExchange_140B3E000(pLock, nExpected, nOwner))
                    break;
                if (--nSpins <= 0)
                {
                    Sleep(0);
                    nSpins += 100000;
                }
                _mm_pause();
            }
        }
    }
    if (pObject)
        _InterlockedExchangeAdd(&pObject->nRefs, 1);
    sub_0000000140B3E0C0(pObject);
    if (pLock)
        *pLock = 0;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        pObject->Destroy();
}
