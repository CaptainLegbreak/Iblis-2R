#include <intrin.h>

struct Counts_140D64F00 { void* pVtable; long nUses; long nWeaks; };
struct Pair_140D64F00 { void* pObject; Counts_140D64F00* pCounts; };
struct Weak_140D64F00
{
    void* pObject; Counts_140D64F00* pCounts;
    Weak_140D64F00(const Pair_140D64F00& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts) { if (pCounts) _InterlockedExchangeAdd(&pCounts->nWeaks, 1); }
    Weak_140D64F00(const Weak_140D64F00& tOther);
    ~Weak_140D64F00();
};
struct Strong_140D64F00
{
    void* pObject; Counts_140D64F00* pCounts;
    Strong_140D64F00(const Pair_140D64F00& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_140D64F00* pC = pCounts;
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
    Strong_140D64F00(const Strong_140D64F00& tOther);
    ~Strong_140D64F00();
};
typedef void (*Callback_140D64F00)(int nId, float fValue, Strong_140D64F00 tTarget, Weak_140D64F00 tOwner);
struct Binding_140D64F00 { void* pUnk00; Callback_140D64F00 pfnCallback; Pair_140D64F00 tOwner; Pair_140D64F00 tTarget; char aUnk30[8]; int nId; };
// 0x0000000140D64F00
void sub_0000000140D64F00(Binding_140D64F00* pBinding, float* pValue)
{
    Callback_140D64F00 pfnCallback = pBinding->pfnCallback;
    pfnCallback(pBinding->nId, *pValue, Strong_140D64F00(pBinding->tTarget), Weak_140D64F00(pBinding->tOwner));
}
