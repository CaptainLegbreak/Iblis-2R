#include <intrin.h>
#include <new>

struct Counts_1412F4DD0
{
    void* pVtable;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared reference whose copy takes a use only while the object is alive (the object pointer is cleared
// otherwise, the control block kept).
struct Strong_1412F4DD0
{
    void* pObject;
    Counts_1412F4DD0* pCounts;

    Strong_1412F4DD0(const Strong_1412F4DD0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_1412F4DD0* pC = pCounts;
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

struct Matrix_1412F4DD0
{
    float m[16];
};

// What the callable captured.
struct Capture_1412F4DD0
{
    void* p00;                              // 0x08
    void* p08;                              // 0x10
    Matrix_1412F4DD0 tMatrix;               // 0x18
    unsigned short n50;                     // 0x58
    Strong_1412F4DD0 tFirst;                // 0x60
    Strong_1412F4DD0 tSecond;               // 0x70
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713728[];   // 0x0000000141713728

struct Callable_1412F4DD0
{
    void** pVtbl;                           // 0x00
    Capture_1412F4DD0 tCapture;             // 0x08

    Callable_1412F4DD0* sub_00000001412F4DD0(Callable_1412F4DD0* pWhere) const;
};

// Copies the callable into pWhere (the base vtable first, then the captures, then its own vtable).
// 0x00000001412F4DD0
Callable_1412F4DD0* Callable_1412F4DD0::sub_00000001412F4DD0(Callable_1412F4DD0* pWhere) const
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCapture) Capture_1412F4DD0(tCapture);
    pWhere->pVtbl = g_0000000141713728;
    return pWhere;
}
