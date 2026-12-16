extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417A2FB0[];   // 0x00000001417A2FB0

struct RefCount_0000000140D65040
{
    void** pVtbl;
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_0000000140D65040
{
    void* pObject;                          // 0x00
    RefCount_0000000140D65040* pWeakRep;    // 0x08
    void* pShared;                          // 0x10
    RefCount_0000000140D65040* pSharedRep;  // 0x18
    char aPad20[8];
    int nValue;                             // 0x28
};

static __declspec(noinline) Handle_0000000140D65040* sub_0000000140D65040(Handle_0000000140D65040* pThis, const Handle_0000000140D65040* pOther);

// 0x0000000140D65040
static Handle_0000000140D65040* sub_0000000140D65040(Handle_0000000140D65040* pThis, const Handle_0000000140D65040* pOther)
{
    pThis->pObject = pOther->pObject;
    pThis->pWeakRep = pOther->pWeakRep;
    if (pThis->pWeakRep)
        _InterlockedExchangeAdd(&pThis->pWeakRep->nWeaks, 1);
    pThis->pShared = pOther->pShared;
    RefCount_0000000140D65040* pRep = pOther->pSharedRep;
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

struct Object_0000000140D64DA0
{
    void** volatile pVtbl;
    void* pOwner;
    Handle_0000000140D65040 tHandle;
};

// 0x0000000140D64DA0
Object_0000000140D64DA0* sub_0000000140D64DA0(const Object_0000000140D64DA0* pThis, Object_0000000140D64DA0* pCopy)
{
    pCopy->pVtbl = g_0000000141717548;
    pCopy->pOwner = pThis->pOwner;
    sub_0000000140D65040(&pCopy->tHandle, &pThis->tHandle);
    pCopy->pVtbl = g_00000001417A2FB0;
    return pCopy;
}
