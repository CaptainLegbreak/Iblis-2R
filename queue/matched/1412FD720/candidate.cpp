#include <intrin.h>
#include <new>

struct Counts_1412FD720
{
    void* pVtable;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared reference whose copy takes a use only while the object is alive (the object pointer is cleared
// otherwise, the control block kept).
struct Strong_1412FD720
{
    void* pObject;
    Counts_1412FD720* pCounts;

    Strong_1412FD720(const Strong_1412FD720& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_1412FD720* pC = pCounts;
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
};

// What the callable captured.
struct Capture_1412FD720
{
    void* p00;                              // 0x08
    void* p08;                              // 0x10
    Strong_1412FD720 tFirst;                // 0x18
    Strong_1412FD720 tSecond;               // 0x28
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141714F78[];   // 0x0000000141714F78

struct Callable_1412FD720
{
    void** pVtbl;                           // 0x00
    Capture_1412FD720 tCapture;             // 0x08

    Callable_1412FD720* sub_00000001412FD720(Callable_1412FD720* pWhere) const;
};

// Copies the callable into pWhere (the base vtable first, then the captures, then its own vtable).
// 0x00000001412FD720
Callable_1412FD720* Callable_1412FD720::sub_00000001412FD720(Callable_1412FD720* pWhere) const
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCapture) Capture_1412FD720(tCapture);
    pWhere->pVtbl = g_0000000141714F78;
    return pWhere;
}
