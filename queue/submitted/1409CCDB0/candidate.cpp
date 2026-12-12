struct D2Block24Strc { long long n[3]; };
struct D2FunctorStrc { const void* volatile pVTable; D2Block24Strc t0; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417619A8[];   // 0x00000001417619A8

// 0x00000001409CCDB0
D2FunctorStrc* sub_00000001409CCDB0(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->t0 = pThis->t0;
    pDest->pVTable = g_00000001417619A8;
    return pDest;
}
