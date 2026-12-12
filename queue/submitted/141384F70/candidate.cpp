struct D2Block32Strc { long long n[4]; };
struct D2FunctorStrc { const void* volatile pVTable; D2Block32Strc t0; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417FFD18[];   // 0x00000001417FFD18

// 0x0000000141384F70
D2FunctorStrc* sub_0000000141384F70(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->t0 = pThis->t0;
    pDest->pVTable = g_00000001417FFD18;
    return pDest;
}
