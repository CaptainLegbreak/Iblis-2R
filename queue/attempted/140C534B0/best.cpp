struct D2Block16Strc { long long n[2]; };
struct D2FunctorStrc { const void* volatile pVTable; void* p0; D2Block16Strc t1; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014178FD48[];   // 0x000000014178FD48

// 0x0000000140C534B0
D2FunctorStrc* sub_0000000140C534B0(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->p0 = pThis->p0;
    pDest->t1 = pThis->t1;
    pDest->pVTable = g_000000014178FD48;
    return pDest;
}
