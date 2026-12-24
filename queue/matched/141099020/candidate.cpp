struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F66A0[];   // 0x00000001416F66A0
extern void* g_00000001416D1E80[];   // 0x00000001416D1E80

struct Value_1411B9530
{
    void MergeFrom(const Value_1411B9530* pOther);   // 0x00000001411B9530

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    void* p30;                              // 0x30
};

struct Bound_141099020
{
    int nId;                                // 0x00
    unsigned long long aText[5];            // 0x08  string: data 0x08, length 0x10
    unsigned long long nValue;              // 0x30
    unsigned long long nCount;              // 0x38
    char unk0x40[0x60 - 0x40];
    Value_1411B9530 tValue;                 // 0x60
};
struct Event141099020
{
    void** pVTable;                         // 0x00
    Bound_141099020 tBound;                 // 0x08
};

__forceinline void CopyBound_141099020(Bound_141099020* pTo, const Bound_141099020* pFrom)
{
    pTo->nId = pFrom->nId;
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->nValue = pFrom->nValue;
    unsigned long long* pCount = &pTo->nCount;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nCount);
    Value_1411B9530* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F66A0;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->p30 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
}

// Constructor from the bound values: copies the id, a text, a value, the count and the held value, then sets the final vtable.
// 0x0000000141099020
Event141099020* sub_0000000141099020(Event141099020* pEvent, const Bound_141099020* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_141099020(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1E80;
    return pEvent;
}
