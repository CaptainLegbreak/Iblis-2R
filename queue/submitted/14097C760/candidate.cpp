struct D2CaptureStrc { double fValue; };
struct D2FunctorStrc { const void* volatile pVTable; D2CaptureStrc tCapture; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern const void* const g_000000014175E768[];   // 0x000000014175E768

// 0x000000014097C760
D2FunctorStrc* sub_000000014097C760(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->tCapture = pThis->tCapture;
    pDest->pVTable = g_000000014175E768;
    return pDest;
}
