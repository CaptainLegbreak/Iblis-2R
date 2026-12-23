struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790880[];   // 0x0000000141790880

struct OptionalText_140C6C080
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bHasValue;                         // 0x28
};

struct Bound_140C6C080
{
    unsigned long long nId;                 // 0x00
    unsigned long long aFirst[5];           // 0x08  string: data 0x08, length 0x10
    int nValue;                             // 0x30
    char unk0x34[0x38 - 0x34];
    OptionalText_140C6C080 tOptional;       // 0x38
    unsigned long long aSecond[5];          // 0x68  string: data 0x68, length 0x70
};
struct Event140C6C080
{
    void** pVTable;                         // 0x00
    Bound_140C6C080 tBound;                 // 0x08
};

__forceinline void CopyOptional_140C6C080(OptionalText_140C6C080* pTo, const OptionalText_140C6C080* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

__forceinline void CopyBound_140C6C080(Bound_140C6C080* pTo, const Bound_140C6C080* pFrom)
{
    pTo->nId = pFrom->nId;
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    pTo->nValue = pFrom->nValue;
    CopyOptional_140C6C080(&pTo->tOptional, &pFrom->tOptional);
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
}

// Constructor from the bound values: copies the id, a text, a value, an optional text and a second text, then sets the final vtable.
// 0x0000000140C6C080
Event140C6C080* sub_0000000140C6C080(Event140C6C080* pEvent, const Bound_140C6C080* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_140C6C080(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141790880;
    return pEvent;
}
