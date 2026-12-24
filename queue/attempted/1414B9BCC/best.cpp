extern "C" long _InterlockedIncrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedIncrement)
struct sub_00000001414B9BCC_Count { void* pVTable; long volatile nUses; };
struct sub_00000001414B9BCC_Ptr { void* pObject; sub_00000001414B9BCC_Count* pCount; };

// 0x00000001414B9BCC
void sub_00000001414B9BCC(sub_00000001414B9BCC_Ptr* pThis, const sub_00000001414B9BCC_Ptr* pOther)
{
    pThis->pObject = 0;
    pThis->pCount = 0;
    if (pOther->pCount)
        _InterlockedIncrement(&pOther->pCount->nUses);
    pThis->pObject = pOther->pObject;
    pThis->pCount = pOther->pCount;
}
