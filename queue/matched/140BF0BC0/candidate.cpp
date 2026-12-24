// Constructs a callable around a capture: a value, a 16-bit field, two objects copied by their own constructors, and a
// trailing value.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3A18[];   // 0x00000001416A3A18

void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040
void sub_000000014011AB00(void* pTo, const void* pFrom);   // 0x000000014011AB00

struct Capture_0000000140BF0BC0
{
    unsigned long long nValue;              // 0x00
    unsigned short nShort;                  // 0x08
    unsigned long long aObject1[6];         // 0x10
    unsigned long long aObject2[5];         // 0x40
    unsigned long long nTail;               // 0x68
};

struct Callable_0000000140BF0BC0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nValue;              // 0x08
    unsigned short nShort;                  // 0x10
    unsigned long long aObject1[6];         // 0x18
    unsigned long long aObject2[5];         // 0x48
    unsigned long long nTail;               // 0x70
};

// 0x0000000140BF0BC0
Callable_0000000140BF0BC0* sub_0000000140BF0BC0(Callable_0000000140BF0BC0* pThis, const Capture_0000000140BF0BC0* pCapture)
{
    pThis->pVtbl = g_000000014162B7F8;
    pThis->nValue = pCapture->nValue;
    pThis->nShort = pCapture->nShort;
    sub_000000014011AB00(pThis->aObject1, pCapture->aObject1);
    String_000000014005D040(pThis->aObject2, pCapture->aObject2);
    pThis->nTail = pCapture->nTail;
    pThis->pVtbl = g_00000001416A3A18;
    return pThis;
}
