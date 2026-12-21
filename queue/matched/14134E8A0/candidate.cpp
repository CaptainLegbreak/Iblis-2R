struct String_140035890;
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA0E8[];   // 0x00000001417FA0E8

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Source_14134E8A0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    const char* pText;                      // 0x10
    unsigned long long nTextLength;         // 0x18
    char unk0x20[0x38 - 0x20];
    unsigned long long nValue;              // 0x38
};

struct Callable_14134E8A0
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    unsigned long long aText[5];            // 0x18  string
    unsigned long long nValue;              // 0x40
};

// Builds the callable from its bound arguments: two pointers, a copy of the text, and the value.
// 0x000000014134E8A0
Callable_14134E8A0* sub_000000014134E8A0(Callable_14134E8A0* pWhere, const Source_14134E8A0* pSource)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pSource->pFirst;
    pWhere->pSecond = pSource->pSecond;
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pWhere->aText), pSource->pText, pSource->nTextLength);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pSource->nValue);
    pWhere->pVtbl = g_00000001417FA0E8;
    return pWhere;
}
