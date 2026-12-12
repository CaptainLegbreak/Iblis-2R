struct D2Block24Strc { long long n[3]; };
struct D2FunctorStrc { const void* volatile pVTable; D2Block24Strc t0; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014175FA10[];   // 0x000000014175FA10

// 0x000000014098F490
D2FunctorStrc* sub_000000014098F490(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->t0 = pThis->t0;
    pDest->pVTable = g_000000014175FA10;
    return pDest;
}
