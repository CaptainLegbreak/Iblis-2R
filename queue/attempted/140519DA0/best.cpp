struct D2PairStrc { long long nA; long long nB; };
struct D2FunctorStrc { const void* volatile pVTable; D2PairStrc tFirst; D2PairStrc tSecond; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_0000000141737EB0[];   // 0x0000000141737EB0

// 0x0000000140519DA0
D2FunctorStrc* sub_0000000140519DA0(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->tFirst = pThis->tFirst;
    pDest->tSecond = pThis->tSecond;
    pDest->pVTable = g_0000000141737EB0;
    return pDest;
}
