struct Text58_140B879B0 { unsigned long long aData[0x58 / 8]; };
struct Text118_140B879B0 { unsigned long long aData[0x118 / 8]; };
struct Text50_140B879B0 { unsigned long long aData[0x50 / 8]; };

struct OptionalText_140B879B0
{
    Text50_140B879B0 tValue;
    bool bHasValue;
};

struct String_1401F2B60;
struct StringView_1401F2B60;
struct String_1400357E0;
struct StringView_14007E3B0;
struct StringView_0000000140B87920;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource);   // 0x000000014007E3B0
String_1400357E0* sub_0000000140B87920(String_1400357E0* pString, const StringView_0000000140B87920* pView);   // 0x0000000140B87920

extern void* g_00000001416505B8[];   // 0x00000001416505B8
extern void* g_00000001416505D0[];   // 0x00000001416505D0

struct Record_140B879B0
{
    void** volatile pVtbl;                  // 0x000
    unsigned char nKind;                    // 0x008
    Text58_140B879B0 tName;                 // 0x010
    Text118_140B879B0 tPath;                // 0x068
    int n180;                               // 0x180
    int n184;                               // 0x184
    bool bHas184;                           // 0x188
    Text58_140B879B0 tLabel;                // 0x190
    OptionalText_140B879B0 tExtra;          // 0x1E8
    void* p240;                             // 0x240
    void* p248;                             // 0x248
    bool bHas248;                           // 0x250
};

static __forceinline void CopyOptional_140B879B0(OptionalText_140B879B0* pThis, const OptionalText_140B879B0* pOther)
{
    pThis->bHasValue = pOther->bHasValue;
    if (pThis->bHasValue)
        sub_0000000140B87920((String_1400357E0*)&pThis->tValue, (const StringView_0000000140B87920*)&pOther->tValue);
}

// Copies a record field by field (base part first, then the derived part).
// 0x0000000140B879B0
void sub_0000000140B879B0(Record_140B879B0* pThis, const Record_140B879B0* pOther)
{
    pThis->pVtbl = g_00000001416505B8;
    pThis->nKind = pOther->nKind;
    sub_00000001401F2B60((String_1401F2B60*)&pThis->tName, (const StringView_1401F2B60*)&pOther->tName);
    sub_000000014007E3B0((String_1400357E0*)&pThis->tPath, (const StringView_14007E3B0*)&pOther->tPath);
    pThis->n180 = pOther->n180;
    pThis->bHas184 = pOther->bHas184;
    if (pThis->bHas184)
        pThis->n184 = pOther->n184;
    pThis->pVtbl = g_00000001416505D0;
    sub_00000001401F2B60((String_1401F2B60*)&pThis->tLabel, (const StringView_1401F2B60*)&pOther->tLabel);
    CopyOptional_140B879B0(&pThis->tExtra, &pOther->tExtra);
    pThis->p240 = pOther->p240;
    pThis->bHas248 = pOther->bHas248;
    if (pThis->bHas248)
        pThis->p248 = pOther->p248;
}
