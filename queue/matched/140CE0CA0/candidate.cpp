#include <intrin.h>

struct Counts_140CE0CA0 { void* pVtable; long nUses; long nWeaks; };
struct Pair_140CE0CA0 { void* pObject; Counts_140CE0CA0* pCounts; };
struct Weak_140CE0CA0
{
    void* pObject; Counts_140CE0CA0* pCounts;
    Weak_140CE0CA0(const Pair_140CE0CA0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts) { if (pCounts) _InterlockedExchangeAdd(&pCounts->nWeaks, 1); }
    Weak_140CE0CA0(const Weak_140CE0CA0& tOther);
    ~Weak_140CE0CA0();
};
struct Strong_140CE0CA0
{
    void* pObject; Counts_140CE0CA0* pCounts;
    Strong_140CE0CA0(const Pair_140CE0CA0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_140CE0CA0* pC = pCounts;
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
    Strong_140CE0CA0(const Strong_140CE0CA0& tOther);
    ~Strong_140CE0CA0();
};
typedef void (*Callback_140CE0CA0)(int nId, float fValue, Strong_140CE0CA0 tTarget, Weak_140CE0CA0 tOwner);
struct Binding_140CE0CA0 { void* pUnk00; Callback_140CE0CA0 pfnCallback; Pair_140CE0CA0 tOwner; Pair_140CE0CA0 tTarget; char aUnk30[8]; int nId; };
// 0x0000000140CE0CA0
void sub_0000000140CE0CA0(Binding_140CE0CA0* pBinding, float* pValue)
{
    Callback_140CE0CA0 pfnCallback = pBinding->pfnCallback;
    pfnCallback(pBinding->nId, *pValue, Strong_140CE0CA0(pBinding->tTarget), Weak_140CE0CA0(pBinding->tOwner));
}
