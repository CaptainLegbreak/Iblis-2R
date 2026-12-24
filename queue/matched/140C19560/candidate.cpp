struct D2CaptureStrc { void* pFirst; void* pSecond; };
struct D2FunctorStrc { const void* volatile pVTable; void* pFirst; void* pSecond; };

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A19E8[];   // 0x00000001416A19E8

// 0x0000000140C19560
D2FunctorStrc* sub_0000000140C19560(D2FunctorStrc* pThis, const D2CaptureStrc* pCapture)
{
    pThis->pVTable = (const void* const*)g_000000014162B7F8;
    pThis->pFirst = pCapture->pFirst;
    pThis->pSecond = pCapture->pSecond;
    pThis->pVTable = (const void* const*)g_00000001416A19E8;
    return pThis;
}
