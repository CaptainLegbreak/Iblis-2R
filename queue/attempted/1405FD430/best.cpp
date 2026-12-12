struct D2PairStrc { long long nA; long long nB; };
struct D2FunctorStrc { const void* volatile pVTable; void* pOwner; D2PairStrc tPair; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014173B2D8[];   // 0x000000014173B2D8

// 0x00000001405FD430
D2FunctorStrc* sub_00000001405FD430(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->pOwner = pThis->pOwner;
    pDest->tPair = pThis->tPair;
    pDest->pVTable = g_000000014173B2D8;
    return pDest;
}
