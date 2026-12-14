extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_140D64F00
{
    void* pVtbl;                // 0x00
    volatile long nUses;        // 0x08
    volatile long nWeaks;       // 0x0C
};

struct WeakRef_140D64F00
{
    void* pObject;
    RefCount_140D64F00* pRef;

    WeakRef_140D64F00(const WeakRef_140D64F00& other)
        : pObject(other.pObject), pRef(other.pRef)
    {
        if (pRef)
            _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    ~WeakRef_140D64F00();
};

struct StrongRef_140D64F00
{
    void* pObject;
    RefCount_140D64F00* pRef;

    StrongRef_140D64F00(const StrongRef_140D64F00& other)
    {
        RefCount_140D64F00* pOther = other.pRef;
        pObject = other.pObject;
        pRef = pOther;
        if (pOther)
        {
            long nCount = pOther->nUses;
            while (nCount)
            {
                long nPrevious = _InterlockedCompareExchange(&pOther->nUses, nCount + 1, nCount);
                if (nPrevious == nCount)
                    return;
                nCount = nPrevious;
            }
            pObject = 0;
        }
    }
    ~StrongRef_140D64F00();
};

typedef void (*Callback_140D64F00)(int, float, StrongRef_140D64F00, WeakRef_140D64F00);

struct Binding_140D64F00
{
    void* pVtbl;                        // 0x00
    Callback_140D64F00 pfnCallback;     // 0x08
    WeakRef_140D64F00 weakFirst;        // 0x10
    StrongRef_140D64F00 weakSecond;     // 0x20
    void* pUnknown30;                   // 0x30
    int nId;                            // 0x38
};

// 0x0000000140D64F00
void sub_0000000140D64F00(Binding_140D64F00* pThis, const float* pValue)
{
    Callback_140D64F00 pfnCallback = pThis->pfnCallback;
    pfnCallback(pThis->nId, *pValue, pThis->weakSecond, pThis->weakFirst);
}
