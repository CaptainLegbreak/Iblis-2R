// Ported by tools/clone_port.py from the verified 0x000000014136C620 (sub_000000014136C620): the same code once relocations are masked.
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEE60[];   // 0x00000001417FEE60

struct OptionalText_14136C620
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bHasValue;                         // 0x28
};

struct Callable_14136C620
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    unsigned long long aText[5];            // 0x10  string: data 0x10, length 0x18
    OptionalText_14136C620 tOptional;       // 0x38
    Payload_1413832F0 tPayload;             // 0x68
    char unk0x78[0x90 - 0x78];
    int nValue;                             // 0x90
};

__forceinline void CopyOptional_14136C620(OptionalText_14136C620* pTo, const OptionalText_14136C620* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pTo->aText), reinterpret_cast<const char*>((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

// Copies the callable into pWhere: the context, the text, the optional text, the payload and a value.
// 0x000000014136C070
Callable_14136C620* sub_000000014136C070(const Callable_14136C620* pThis, Callable_14136C620* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pWhere->aText), reinterpret_cast<const char*>((const void*)pThis->aText[0]), pThis->aText[1]);
    CopyOptional_14136C620(&pWhere->tOptional, &pThis->tOptional);
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    pWhere->nValue = pThis->nValue;
    pWhere->pVtbl = g_00000001417FEE60;
    return pWhere;
}
