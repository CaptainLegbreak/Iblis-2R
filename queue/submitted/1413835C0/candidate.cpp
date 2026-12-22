#include <intrin.h>
#include <new>

struct Counts_1413835C0
{
    void* pVtable;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared reference whose copy takes a use only while the object is alive (the object pointer is cleared
// otherwise, the control block kept).
struct Strong_1413835C0
{
    void* pObject;
    Counts_1413835C0* pCounts;

    Strong_1413835C0(const Strong_1413835C0& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_1413835C0* pC = pCounts;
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

struct Matrix_1413835C0
{
    float m[16];
};

// What the callable captured.
struct Capture_1413835C0
{
    void* p00;                              // 0x08
    void* p08;                              // 0x10
    Matrix_1413835C0 tMatrix;               // 0x18
    unsigned short n50;                     // 0x58
    Strong_1413835C0 tFirst;                // 0x60
    Strong_1413835C0 tSecond;               // 0x70
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FFDD8[];   // 0x00000001417FFDD8

struct Callable_1413835C0
{
    void** pVtbl;                           // 0x00
    Capture_1413835C0 tCapture;             // 0x08

    Callable_1413835C0* sub_00000001413835C0(Callable_1413835C0* pWhere) const;
};

// Copies the callable into pWhere (the base vtable first, then the captures, then its own vtable).
// 0x00000001413835C0
Callable_1413835C0* Callable_1413835C0::sub_00000001413835C0(Callable_1413835C0* pWhere) const
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCapture) Capture_1413835C0(tCapture);
    pWhere->pVtbl = g_00000001417FFDD8;
    return pWhere;
}
