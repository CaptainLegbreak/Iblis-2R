#include <intrin.h>

struct Counts_140CE0B80 { void* pVtable; long nUses; long nWeaks; };
struct Pair_140CE0B80 { void* pObject; Counts_140CE0B80* pCounts; };
struct Weak_140CE0B80
{
    void* pObject; Counts_140CE0B80* pCounts;
    Weak_140CE0B80(const Pair_140CE0B80& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts) { if (pCounts) _InterlockedExchangeAdd(&pCounts->nWeaks, 1); }
    Weak_140CE0B80(const Weak_140CE0B80& tOther);
    ~Weak_140CE0B80();
};
struct Strong_140CE0B80
{
    void* pObject; Counts_140CE0B80* pCounts;
    Strong_140CE0B80(const Pair_140CE0B80& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_140CE0B80* pC = pCounts;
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
    Strong_140CE0B80(const Strong_140CE0B80& tOther);
    ~Strong_140CE0B80();
};
typedef void (*Callback_140CE0B80)(int nId, int nValue, Strong_140CE0B80 tTarget, Weak_140CE0B80 tOwner);
struct Binding_140CE0B80 { void* pUnk00; Callback_140CE0B80 pfnCallback; Pair_140CE0B80 tOwner; Pair_140CE0B80 tTarget; char aUnk30[8]; int nId; };
// 0x0000000140CE0B80
void sub_0000000140CE0B80(Binding_140CE0B80* pBinding, int* pValue)
{
    Callback_140CE0B80 pfnCallback = pBinding->pfnCallback;
    pfnCallback(pBinding->nId, *pValue, Strong_140CE0B80(pBinding->tTarget), Weak_140CE0B80(pBinding->tOwner));
}
