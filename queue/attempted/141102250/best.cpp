struct D2Block16Strc { long long n[2]; };
struct D2FunctorStrc { const void* volatile pVTable; void* p0; D2Block16Strc t1; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417BE4B8[];   // 0x00000001417BE4B8

// 0x0000000141102250
D2FunctorStrc* sub_0000000141102250(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->p0 = pThis->p0;
    pDest->t1 = pThis->t1;
    pDest->pVTable = g_00000001417BE4B8;
    return pDest;
}
