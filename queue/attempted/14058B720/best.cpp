// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(volatile long* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs takes refcounted object pointer in rcx

struct Resource_14058B720
{
    unsigned char aPad0[0xC4];
    volatile long nRefCount;        // 0xC4
    unsigned char nState;           // 0xC8
};

struct SmartPtr_14058B720
{
    Resource_14058B720* pObj;
};

struct FindResult_14058B720
{
    Resource_14058B720* pObj;       // 0x00
    bool bFlag;                     // 0x08
};

void sub_00000001405AD0C0(void* pThis, FindResult_14058B720* pOut, void* pArg1, void* pArg2);   // 0x00000001405AD0C0
void sub_00000001409541D0(SmartPtr_14058B720* pCopy, void** ppNull);   // 0x00000001409541D0

// 0x000000014058B720
SmartPtr_14058B720* sub_000000014058B720(void* pThis, SmartPtr_14058B720* pOut, void* pArg1, void* pArg2, void* pUnused)
{
    FindResult_14058B720 tRes;
    sub_00000001405AD0C0(pThis, &tRes, pArg1, pArg2);
    if (!tRes.pObj)
    {
        pOut->pObj = nullptr;
        return pOut;
    }

    if (tRes.pObj->nState != 4 && !tRes.bFlag)
    {
        pUnused = nullptr;
        SmartPtr_14058B720 tCopy;
        tCopy.pObj = tRes.pObj;
        _InterlockedExchangeAdd(&tRes.pObj->nRefCount, 1);
        sub_00000001409541D0(&tCopy, &pUnused);
    }

    pOut->pObj = tRes.pObj;
    _InterlockedExchangeAdd(&tRes.pObj->nRefCount, 1);
    sub_000000014091C340(tRes.pObj);
    return pOut;
}
