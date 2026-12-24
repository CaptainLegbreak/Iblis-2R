extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B5A40[];   // 0x00000001416B5A40

struct RefCount_0000000140CE0DE0
{
    void** pVtbl;
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_0000000140CE0DE0
{
    void* pObject;                          // 0x00
    RefCount_0000000140CE0DE0* pWeakRep;    // 0x08
    void* pShared;                          // 0x10
    RefCount_0000000140CE0DE0* pSharedRep;  // 0x18
    char aPad20[8];
    int nValue;                             // 0x28
};

static __declspec(noinline) Handle_0000000140CE0DE0* sub_0000000140CE0DE0(Handle_0000000140CE0DE0* pThis, const Handle_0000000140CE0DE0* pOther);

// 0x0000000140CE0DE0
static Handle_0000000140CE0DE0* sub_0000000140CE0DE0(Handle_0000000140CE0DE0* pThis, const Handle_0000000140CE0DE0* pOther)
{
    pThis->pObject = pOther->pObject;
    pThis->pWeakRep = pOther->pWeakRep;
    if (pThis->pWeakRep)
        _InterlockedExchangeAdd(&pThis->pWeakRep->nWeaks, 1);
    pThis->pShared = pOther->pShared;
    RefCount_0000000140CE0DE0* pRep = pOther->pSharedRep;
    pThis->pSharedRep = pRep;
    if (pRep)
    {
        long nCount = pRep->nUses;
        bool bLocked = false;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
            if (nOld == nCount)
            {
                bLocked = true;
                break;
            }
            nCount = nOld;
        }
        if (!bLocked)
            pThis->pShared = nullptr;
    }
    pThis->nValue = pOther->nValue;
    return pThis;
}

struct Object_0000000140CE0C60
{
    void** volatile pVtbl;
    void* pOwner;
    Handle_0000000140CE0DE0 tHandle;
};

// 0x0000000140CE0C60
Object_0000000140CE0C60* sub_0000000140CE0C60(const Object_0000000140CE0C60* pThis, Object_0000000140CE0C60* pCopy)
{
    pCopy->pVtbl = g_000000014162B7F8;
    pCopy->pOwner = pThis->pOwner;
    sub_0000000140CE0DE0(&pCopy->tHandle, &pThis->tHandle);
    pCopy->pVtbl = g_00000001416B5A40;
    return pCopy;
}
