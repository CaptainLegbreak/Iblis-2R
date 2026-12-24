struct String_140035890;
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA2A0[];   // 0x00000001417FA2A0

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Callable_14134E120
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    unsigned long long aText[5];            // 0x18  string: data 0x18, length 0x20
    Payload_1413832F0 tPayload;             // 0x40
    char unk0x50[0x68 - 0x50];
    unsigned long long nValue;              // 0x68
};

// Copies the callable into pWhere: the two pointers, the text, the payload and the value.
// 0x000000014134E120
Callable_14134E120* sub_000000014134E120(const Callable_14134E120* pThis, Callable_14134E120* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pWhere->aText), reinterpret_cast<const char*>((const void*)pThis->aText[0]), pThis->aText[1]);
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001417FA2A0;
    return pWhere;
}
