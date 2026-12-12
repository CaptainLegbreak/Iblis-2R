extern "C" long _InterlockedIncrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedIncrement)
struct sub_000000014154820C_Count { void* pVTable; long volatile nUses; };
struct sub_000000014154820C_Ptr { void* pObject; sub_000000014154820C_Count* pCount; };

// 0x000000014154820C
void sub_000000014154820C(sub_000000014154820C_Ptr* pThis, const sub_000000014154820C_Ptr* pOther)
{
    pThis->pObject = 0;
    pThis->pCount = 0;
    if (pOther->pCount)
        _InterlockedIncrement(&pOther->pCount->nUses);
    pThis->pObject = pOther->pObject;
    pThis->pCount = pOther->pCount;
}
