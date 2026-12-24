#include <intrin.h>
#include <new>

struct Counts_1412F4F00
{
    void* pVtable;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared reference whose copy takes a use only while the object is alive (the object pointer is cleared
// otherwise, the control block kept).
struct Strong_1412F4F00
{
    void* pObject;
    Counts_1412F4F00* pCounts;

    Strong_1412F4F00(const Strong_1412F4F00& tFrom) : pObject(tFrom.pObject), pCounts(tFrom.pCounts)
    {
        Counts_1412F4F00* pC = pCounts;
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

struct Matrix_1412F4F00
{
    float m[16];
};

// What the callable captured.
struct Capture_1412F4F00
{
    void* p00;                              // 0x08
    void* p08;                              // 0x10
    Matrix_1412F4F00 tMatrix;               // 0x18
    unsigned short n50;                     // 0x58
    Strong_1412F4F00 tFirst;                // 0x60
    Strong_1412F4F00 tSecond;               // 0x70
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713A40[];   // 0x0000000141713A40

struct Callable_1412F4F00
{
    void** pVtbl;                           // 0x00
    Capture_1412F4F00 tCapture;             // 0x08

    Callable_1412F4F00* sub_00000001412F4F00(Callable_1412F4F00* pWhere) const;
};

// Copies the callable into pWhere (the base vtable first, then the captures, then its own vtable).
// 0x00000001412F4F00
Callable_1412F4F00* Callable_1412F4F00::sub_00000001412F4F00(Callable_1412F4F00* pWhere) const
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCapture) Capture_1412F4F00(tCapture);
    pWhere->pVtbl = g_0000000141713A40;
    return pWhere;
}
