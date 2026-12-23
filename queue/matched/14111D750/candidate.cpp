struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E3BB0[];   // 0x00000001417E3BB0
extern void* g_00000001417BF430[];   // 0x00000001417BF430

struct Value_14123DDA0
{
    void MergeFrom(const Value_14123DDA0* pOther);   // 0x000000014123DDA0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    void* p30;                              // 0x30
};

struct Bound_14111D750
{
    int nId;                                // 0x00
    unsigned long long aText[5];            // 0x08  string: data 0x08, length 0x10
    unsigned long long nValue;              // 0x30
    unsigned long long nCount;              // 0x38
    char unk0x40[0x60 - 0x40];
    Value_14123DDA0 tValue;                 // 0x60
};
struct Event14111D750
{
    void** pVTable;                         // 0x00
    Bound_14111D750 tBound;                 // 0x08
};

__forceinline void CopyBound_14111D750(Bound_14111D750* pTo, const Bound_14111D750* pFrom)
{
    pTo->nId = pFrom->nId;
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->nValue = pFrom->nValue;
    unsigned long long* pCount = &pTo->nCount;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nCount);
    Value_14123DDA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E3BB0;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->p30 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
}

// Constructor from the bound values: copies the id, a text, a value, the count and the held value, then sets the final vtable.
// 0x000000014111D750
Event14111D750* sub_000000014111D750(Event14111D750* pEvent, const Bound_14111D750* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14111D750(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BF430;
    return pEvent;
}
