struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3AA8[];   // 0x00000001416A3AA8

struct OptionalText_140BF0C30
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bHasValue;                         // 0x28
};

struct Bound_140BF0C30
{
    unsigned long long nId;                 // 0x00
    unsigned long long aFirst[5];           // 0x08  string: data 0x08, length 0x10
    int nValue;                             // 0x30
    char unk0x34[0x38 - 0x34];
    OptionalText_140BF0C30 tOptional;       // 0x38
    unsigned long long aSecond[5];          // 0x68  string: data 0x68, length 0x70
};
struct Event140BF0C30
{
    void** pVTable;                         // 0x00
    Bound_140BF0C30 tBound;                 // 0x08
};

__forceinline void CopyOptional_140BF0C30(OptionalText_140BF0C30* pTo, const OptionalText_140BF0C30* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

__forceinline void CopyBound_140BF0C30(Bound_140BF0C30* pTo, const Bound_140BF0C30* pFrom)
{
    pTo->nId = pFrom->nId;
    sub_000000014005CDB0((String_1400357E0*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    pTo->nValue = pFrom->nValue;
    CopyOptional_140BF0C30(&pTo->tOptional, &pFrom->tOptional);
    sub_000000014005CDB0((String_1400357E0*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
}

// Constructor from the bound values: copies the id, a text, a value, an optional text and a second text, then sets the final vtable.
// 0x0000000140BF0C30
Event140BF0C30* sub_0000000140BF0C30(Event140BF0C30* pEvent, const Bound_140BF0C30* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_140BF0C30(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416A3AA8;
    return pEvent;
}
