#include <intrin.h>
#include <new>

struct Counts_14138C150
{
    void* pVtable;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared reference whose copy takes a use only while the object is alive (the object pointer is cleared
// otherwise, the control block kept).
struct Strong_14138C150
{
    void* pObject;
    Counts_14138C150* pCounts;

    Strong_14138C150(const Strong_14138C150& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_14138C150* pC = pCounts;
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
struct Capture_14138C150
{
    void* p00;                              // 0x08
    void* p08;                              // 0x10
    Strong_14138C150 tFirst;                // 0x18
    Strong_14138C150 tSecond;               // 0x28
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141802118[];   // 0x0000000141802118

struct Callable_14138C150
{
    void** pVtbl;                           // 0x00
    Capture_14138C150 tCapture;             // 0x08

    Callable_14138C150* sub_000000014138C150(Callable_14138C150* pWhere) const;
};

// Copies the callable into pWhere (the base vtable first, then the captures, then its own vtable).
// 0x000000014138C150
Callable_14138C150* Callable_14138C150::sub_000000014138C150(Callable_14138C150* pWhere) const
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCapture) Capture_14138C150(tCapture);
    pWhere->pVtbl = g_0000000141802118;
    return pWhere;
}
