// Constructs a callable around a capture: a value, a flag, two objects copied by their own constructor, and a
// trailing value.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791230[];   // 0x0000000141791230

void String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060

struct Capture_0000000140C6D300
{
    unsigned long long nValue;              // 0x00
    bool bFlag;                             // 0x08
    unsigned long long aObject1[5];                 // 0x10
    unsigned long long aObject2[5];                 // 0x38
    unsigned long long nTail;               // 0x60
};

struct Callable_0000000140C6D300
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nValue;              // 0x08
    bool bFlag;                             // 0x10
    unsigned long long aObject1[5];                 // 0x18
    unsigned long long aObject2[5];                 // 0x40
    unsigned long long nTail;               // 0x68
};

// 0x0000000140C6D300
Callable_0000000140C6D300* sub_0000000140C6D300(Callable_0000000140C6D300* pThis, const Capture_0000000140C6D300* pCapture)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->nValue = pCapture->nValue;
    pThis->bFlag = pCapture->bFlag;
    String_000000014005D060(pThis->aObject1, pCapture->aObject1);
    String_000000014005D060(pThis->aObject2, pCapture->aObject2);
    pThis->nTail = pCapture->nTail;
    pThis->pVtbl = g_0000000141791230;
    return pThis;
}
