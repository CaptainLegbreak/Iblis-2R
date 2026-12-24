// Ported by tools/clone_port.py from the verified 0x00000001412DDDE0 (sub_00000001412DDDE0): the same code once relocations are masked.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711AE0[];   // 0x0000000141711AE0

struct OptionalText_1412DDDE0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bHasValue;                         // 0x28
};

struct Callable_1412DDDE0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    unsigned long long aText[5];            // 0x10  string: data 0x10, length 0x18
    OptionalText_1412DDDE0 tOptional;       // 0x38
    Payload_1412F4B00 tPayload;             // 0x68
    char unk0x78[0x90 - 0x78];
    int nValue;                             // 0x90
};

__forceinline void CopyOptional_1412DDDE0(OptionalText_1412DDDE0* pTo, const OptionalText_1412DDDE0* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(pTo->aText), reinterpret_cast<const char*>((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

// Copies the callable into pWhere: the context, the text, the optional text, the payload and a value.
// 0x00000001412DD810
Callable_1412DDDE0* sub_00000001412DD810(const Callable_1412DDDE0* pThis, Callable_1412DDDE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(pWhere->aText), reinterpret_cast<const char*>((const void*)pThis->aText[0]), pThis->aText[1]);
    CopyOptional_1412DDDE0(&pWhere->tOptional, &pThis->tOptional);
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->nValue = pThis->nValue;
    pWhere->pVtbl = g_0000000141711AE0;
    return pWhere;
}
