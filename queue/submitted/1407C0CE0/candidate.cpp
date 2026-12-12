struct D2Block24Strc { long long n[3]; };
struct D2FunctorStrc { const void* volatile pVTable; D2Block24Strc t0; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_0000000141753F50[];   // 0x0000000141753F50

// 0x00000001407C0CE0
D2FunctorStrc* sub_00000001407C0CE0(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->t0 = pThis->t0;
    pDest->pVTable = g_0000000141753F50;
    return pDest;
}
