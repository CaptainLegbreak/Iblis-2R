struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F6A30[];   // 0x00000001416F6A30
extern void* g_00000001416D1E50[];   // 0x00000001416D1E50

struct Value_1411B9E60
{
    void MergeFrom(const Value_1411B9E60* pOther);   // 0x00000001411B9E60

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    void* p30;                              // 0x30
};

struct Bound_1410990C0
{
    int nId;                                // 0x00
    unsigned long long aText[5];            // 0x08  string: data 0x08, length 0x10
    unsigned long long nValue;              // 0x30
    unsigned long long nCount;              // 0x38
    char unk0x40[0x60 - 0x40];
    Value_1411B9E60 tValue;                 // 0x60
};
struct Event1410990C0
{
    void** pVTable;                         // 0x00
    Bound_1410990C0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410990C0(Bound_1410990C0* pTo, const Bound_1410990C0* pFrom)
{
    pTo->nId = pFrom->nId;
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->nValue = pFrom->nValue;
    unsigned long long* pCount = &pTo->nCount;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nCount);
    Value_1411B9E60* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F6A30;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->p30 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
}

// Constructor from the bound values: copies the id, a text, a value, the count and the held value, then sets the final vtable.
// 0x00000001410990C0
Event1410990C0* sub_00000001410990C0(Event1410990C0* pEvent, const Bound_1410990C0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1410990C0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1E50;
    return pEvent;
}
