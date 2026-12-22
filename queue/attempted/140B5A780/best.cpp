extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long long _InterlockedCompareExchange64(long long volatile* pDestination, long long nExchange, long long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void _mm_pause();
#pragma intrinsic(_InterlockedCompareExchange64, _InterlockedExchangeAdd, _mm_pause)

union Status_140B5A780
{
    struct
    {
        unsigned char nResult;              // 0x00
        unsigned char nError;               // 0x01
    };
    unsigned short nBoth;
};

struct Object_140B5A780
{
    virtual void Unknown00();
    virtual void Destroy();                 // +0x08
    volatile long nRefs;                    // 0x08
    char unk0x0C[0x10 - 0x0C];
    void* pArg1;                            // 0x10
    void* pArg2;                            // 0x18
    void (*pfnDone)(void* pContext, void* pArg1, void* pArg2);   // 0x20
    void* pContext;                         // 0x28
    Status_140B5A780 tStatus;               // 0x30
    bool bCancelled;                        // 0x32
    char unk0x33[0x38 - 0x33];
    volatile long long nOwner;              // 0x38 (owning thread id + 1, 0 when free)
    char unk0x40[0xA0 - 0x40];
    unsigned char nCheck;                   // 0xA0
};

// Stores nDesired when the value is nExpected; otherwise puts the value found in nExpected.
inline bool CompareExchange_140B5A780(long long volatile* pValue, long long& nExpected, long long nDesired)
{
    long long nPrevious = _InterlockedCompareExchange64(pValue, nDesired, nExpected);
    if (nPrevious == nExpected)
        return true;
    nExpected = nPrevious;
    return false;
}

bool sub_0000000140B5A880(Object_140B5A780* pObject);   // 0x0000000140B5A880

// Completes the request under its recursive lock, holding a reference: a cancelled request reports status 2;
// otherwise it reports success unless its check (when it has one) fails, and then calls its completion callback.
// 0x0000000140B5A780
void sub_0000000140B5A780(Object_140B5A780* pObject)
{
    long long volatile* pLock = &pObject->nOwner;
    long long nOwner = (unsigned long long)GetCurrentThreadId() + 1;
    long long nExpected = 0;
    if (!CompareExchange_140B5A780(pLock, nExpected, nOwner))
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
                if (CompareExchange_140B5A780(pLock, nExpected, nOwner))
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
    if (pObject->bCancelled)
        pObject->tStatus.nBoth = 2;
    else
    {
        unsigned int nOk = 1;
        if (pObject->nCheck == 1)
        {
            nOk = sub_0000000140B5A880(pObject);
            if (!nOk)
                goto unlock;
        }
        pObject->tStatus.nResult = (unsigned char)nOk;
        pObject->tStatus.nError = 0;
    }
    if (pObject->pfnDone)
        pObject->pfnDone(pObject->pContext, pObject->pArg1, pObject->pArg2);
unlock:
    if (pLock)
        *pLock = 0;
    if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        pObject->Destroy();
}
