// Constructs a callable around a capture: a value, a 16-bit field, two objects copied by their own constructors, and a
// trailing value.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417907F0[];   // 0x00000001417907F0

void String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060
void sub_000000014013FF20(void* pTo, const void* pFrom);   // 0x000000014013FF20

struct Capture_0000000140C6C010
{
    unsigned long long nValue;              // 0x00
    unsigned short nShort;                  // 0x08
    unsigned long long aObject1[6];         // 0x10
    unsigned long long aObject2[5];         // 0x40
    unsigned long long nTail;               // 0x68
};

struct Callable_0000000140C6C010
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nValue;              // 0x08
    unsigned short nShort;                  // 0x10
    unsigned long long aObject1[6];         // 0x18
    unsigned long long aObject2[5];         // 0x48
    unsigned long long nTail;               // 0x70
};

// 0x0000000140C6C010
Callable_0000000140C6C010* sub_0000000140C6C010(Callable_0000000140C6C010* pThis, const Capture_0000000140C6C010* pCapture)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->nValue = pCapture->nValue;
    pThis->nShort = pCapture->nShort;
    sub_000000014013FF20(pThis->aObject1, pCapture->aObject1);
    String_000000014005D060(pThis->aObject2, pCapture->aObject2);
    pThis->nTail = pCapture->nTail;
    pThis->pVtbl = g_00000001417907F0;
    return pThis;
}
