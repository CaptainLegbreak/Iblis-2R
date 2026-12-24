struct D2CaptureStrc { float fValue; };
struct D2FunctorStrc { const void* volatile pVTable; D2CaptureStrc tCapture; };

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_0000000141672128[];   // 0x0000000141672128

// 0x0000000140909710
D2FunctorStrc* sub_0000000140909710(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = (const void* const*)g_000000014162B7F8;
    pDest->tCapture = pThis->tCapture;
    pDest->pVTable = g_0000000141672128;
    return pDest;
}
