struct D2CaptureStrc { long long nA; long long nB; long long nC; long long nD; };
struct D2FunctorStrc { const void* volatile pVTable; D2CaptureStrc tCapture; };

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417592B0[];   // 0x00000001417592B0

// 0x000000014084C400
D2FunctorStrc* sub_000000014084C400(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->tCapture = pThis->tCapture;
    pDest->pVTable = g_00000001417592B0;
    return pDest;
}
