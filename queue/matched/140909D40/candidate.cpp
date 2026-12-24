struct D2CaptureStrc { double fValue; };
struct D2FunctorStrc { const void* volatile pVTable; D2CaptureStrc tCapture; };

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_0000000141672230[];   // 0x0000000141672230

// 0x0000000140909D40
D2FunctorStrc* sub_0000000140909D40(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = (const void* const*)g_000000014162B7F8;
    pDest->tCapture = pThis->tCapture;
    pDest->pVTable = g_0000000141672230;
    return pDest;
}
