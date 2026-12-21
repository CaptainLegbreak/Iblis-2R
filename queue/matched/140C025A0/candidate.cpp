struct Text58_140C025A0 { unsigned long long aData[0x58 / 8]; };
struct Text118_140C025A0 { unsigned long long aData[0x118 / 8]; };
struct Text50_140C025A0 { unsigned long long aData[0x50 / 8]; };

struct OptionalText_140C025A0
{
    Text50_140C025A0 tValue;
    bool bHasValue;
};

struct String_140237810;
struct StringView_140237810;
struct String_140035890;
struct StringView_14008DAA0;
struct StringView_0000000140C02510;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
String_140035890* sub_000000014008DAA0(String_140035890* pString, const StringView_14008DAA0* pSource);   // 0x000000014008DAA0
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView);   // 0x0000000140C02510

extern void* g_000000014173D5E8[];   // 0x000000014173D5E8
extern void* g_000000014173D600[];   // 0x000000014173D600

struct Record_140C025A0
{
    void** volatile pVtbl;                  // 0x000
    unsigned char nKind;                    // 0x008
    Text58_140C025A0 tName;                 // 0x010
    Text118_140C025A0 tPath;                // 0x068
    int n180;                               // 0x180
    int n184;                               // 0x184
    bool bHas184;                           // 0x188
    Text58_140C025A0 tLabel;                // 0x190
    OptionalText_140C025A0 tExtra;          // 0x1E8
    void* p240;                             // 0x240
    void* p248;                             // 0x248
    bool bHas248;                           // 0x250
};

static __forceinline void CopyOptional_140C025A0(OptionalText_140C025A0* pThis, const OptionalText_140C025A0* pOther)
{
    pThis->bHasValue = pOther->bHasValue;
    if (pThis->bHasValue)
        sub_0000000140C02510((String_140035890*)&pThis->tValue, (const StringView_0000000140C02510*)&pOther->tValue);
}

// Copies a record field by field (base part first, then the derived part).
// 0x0000000140C025A0
void sub_0000000140C025A0(Record_140C025A0* pThis, const Record_140C025A0* pOther)
{
    pThis->pVtbl = g_000000014173D5E8;
    pThis->nKind = pOther->nKind;
    sub_0000000140237810((String_140237810*)&pThis->tName, (const StringView_140237810*)&pOther->tName);
    sub_000000014008DAA0((String_140035890*)&pThis->tPath, (const StringView_14008DAA0*)&pOther->tPath);
    pThis->n180 = pOther->n180;
    pThis->bHas184 = pOther->bHas184;
    if (pThis->bHas184)
        pThis->n184 = pOther->n184;
    pThis->pVtbl = g_000000014173D600;
    sub_0000000140237810((String_140237810*)&pThis->tLabel, (const StringView_140237810*)&pOther->tLabel);
    CopyOptional_140C025A0(&pThis->tExtra, &pOther->tExtra);
    pThis->p240 = pOther->p240;
    pThis->bHas248 = pOther->bHas248;
    if (pThis->bHas248)
        pThis->p248 = pOther->p248;
}
