
struct D2FunctorStrc { const void* volatile pVTable; void* p0; void* p1; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417DD108[];   // 0x00000001417DD108

// 0x000000014120A2C0
D2FunctorStrc* sub_000000014120A2C0(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->p0 = pThis->p0;
    pDest->p1 = pThis->p1;
    pDest->pVTable = g_00000001417DD108;
    return pDest;
}
