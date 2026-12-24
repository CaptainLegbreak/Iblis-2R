// Constructs a callable around a capture: a value, a flag, two objects copied by their own constructor, and a
// trailing value.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3C88[];   // 0x00000001416A3C88

void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040

struct Capture_0000000140BF1EB0
{
    unsigned long long nValue;              // 0x00
    bool bFlag;                             // 0x08
    unsigned long long aObject1[5];                 // 0x10
    unsigned long long aObject2[5];                 // 0x38
    unsigned long long nTail;               // 0x60
};

struct Callable_0000000140BF1EB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nValue;              // 0x08
    bool bFlag;                             // 0x10
    unsigned long long aObject1[5];                 // 0x18
    unsigned long long aObject2[5];                 // 0x40
    unsigned long long nTail;               // 0x68
};

// 0x0000000140BF1EB0
Callable_0000000140BF1EB0* sub_0000000140BF1EB0(Callable_0000000140BF1EB0* pThis, const Capture_0000000140BF1EB0* pCapture)
{
    pThis->pVtbl = g_000000014162B7F8;
    pThis->nValue = pCapture->nValue;
    pThis->bFlag = pCapture->bFlag;
    String_000000014005D040(pThis->aObject1, pCapture->aObject1);
    String_000000014005D040(pThis->aObject2, pCapture->aObject2);
    pThis->nTail = pCapture->nTail;
    pThis->pVtbl = g_00000001416A3C88;
    return pThis;
}
