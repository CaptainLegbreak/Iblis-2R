struct D2CaptureStrc { void* pFirst; void* pSecond; };
struct D2FunctorStrc { const void* volatile pVTable; void* pFirst; void* pSecond; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern const void* const g_000000014178EF40[];   // 0x000000014178EF40
// iblis: differs legacy source spelling; ABI-identical to the verified type

// 0x0000000140C94E90
D2FunctorStrc* sub_0000000140C94E90(D2FunctorStrc* pThis, const D2CaptureStrc* pCapture)
{
    pThis->pVTable = g_0000000141717548;
    pThis->pFirst = pCapture->pFirst;
    pThis->pSecond = pCapture->pSecond;
    pThis->pVTable = g_000000014178EF40;
    return pThis;
}
