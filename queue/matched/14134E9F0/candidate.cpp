extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA2A0[];   // 0x00000001417FA2A0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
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

struct Source_14134E9F0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    const char* pText;                      // 0x10
    unsigned long long nTextLength;         // 0x18
    char unk0x20[0x38 - 0x20];
    Payload_1413832F0 tPayload;             // 0x38
    char unk0x48[0x60 - 0x48];
    unsigned long long nValue;              // 0x60
};

struct Callable_14134E9F0
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    unsigned long long aText[5];            // 0x18  string: data 0x18, length 0x20
    Payload_1413832F0 tPayload;             // 0x40
    char unk0x50[0x68 - 0x50];
    unsigned long long nValue;              // 0x68
};

// Builds the callable from its bound arguments: two pointers, a copy of the text, a copy of the payload and the value.
// 0x000000014134E9F0
Callable_14134E9F0* sub_000000014134E9F0(Callable_14134E9F0* pWhere, const Source_14134E9F0* pSource)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pSource->pFirst;
    pWhere->pSecond = pSource->pSecond;
    sub_000000014005CDA0(pWhere->aText, pSource->pText, pSource->nTextLength);
    new (&pWhere->tPayload) Payload_1413832F0(pSource->tPayload);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pSource->nValue);
    pWhere->pVtbl = g_00000001417FA2A0;
    return pWhere;
}
