struct D2Block32Strc { long long n[4]; };
struct D2FunctorStrc { const void* volatile pVTable; D2Block32Strc t0; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014175FB58[];   // 0x000000014175FB58

// 0x0000000140993670
D2FunctorStrc* sub_0000000140993670(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->t0 = pThis->t0;
    pDest->pVTable = g_000000014175FB58;
    return pDest;
}
