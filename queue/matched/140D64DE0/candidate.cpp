extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)
struct Counts_140D64DE0 { void* pVtable; long nUses; long nWeaks; };
struct Pair_140D64DE0 { void* pObject; Counts_140D64DE0* pCounts; };
struct Weak_140D64DE0
{
    void* pObject; Counts_140D64DE0* pCounts;
    Weak_140D64DE0(const Pair_140D64DE0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts) { if (pCounts) _InterlockedExchangeAdd(&pCounts->nWeaks, 1); }
    Weak_140D64DE0(const Weak_140D64DE0& tOther);
    ~Weak_140D64DE0();
};
struct Strong_140D64DE0
{
    void* pObject; Counts_140D64DE0* pCounts;
    Strong_140D64DE0(const Pair_140D64DE0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_140D64DE0* pC = pCounts;
        if (pC)
        {
            long n = pC->nUses;
            if (n)
            {
                do
                {
                    long nOld = _InterlockedCompareExchange(&pC->nUses, n + 1, n);
                    if (nOld == n)
                        return;
                    n = nOld;
                } while (n);
            }
            pObject = 0;
        }
    }
    Strong_140D64DE0(const Strong_140D64DE0& tOther);
    ~Strong_140D64DE0();
};
typedef void (*Callback_140D64DE0)(int nId, int nValue, Strong_140D64DE0 tTarget, Weak_140D64DE0 tOwner);
struct Binding_140D64DE0 { void* pUnk00; Callback_140D64DE0 pfnCallback; Pair_140D64DE0 tOwner; Pair_140D64DE0 tTarget; char aUnk30[8]; int nId; };
// 0x0000000140D64DE0
void sub_0000000140D64DE0(Binding_140D64DE0* pBinding, int* pValue)
{
    Callback_140D64DE0 pfnCallback = pBinding->pfnCallback;
    pfnCallback(pBinding->nId, *pValue, Strong_140D64DE0(pBinding->tTarget), Weak_140D64DE0(pBinding->tOwner));
}
