extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416F3200[];   // 0x00000001416F3200
extern void* g_00000001416D00A0[];   // 0x00000001416D00A0

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Value_14106A410
{
    void MergeFrom(const Value_14106A410* pOther);   // 0x000000014119AE50

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
    int n34;                                // 0x34
    void* p38;                              // 0x38
    bool b40;                               // 0x40
};

struct Bound_14106A410
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_14106A410 tValue;                 // 0x28
};

struct Callable_14106A410
{
    void** pVtbl;                           // 0x00
    Bound_14106A410 tBound;                 // 0x08
};

__forceinline void CopyBound_14106A410(Bound_14106A410* pTo, const Bound_14106A410* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    Value_14106A410* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F3200;
    pValue->p08 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->n30 = 0;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->b40 = false;
    pValue->p38 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
}

// Constructs the callable from a bound value: copies the count and the held value.
// 0x000000014106A410
Callable_14106A410* sub_000000014106A410(Callable_14106A410* pThis, const Bound_14106A410* pFrom)
{
    pThis->pVtbl = g_000000014162B7F8;
    CopyBound_14106A410(&pThis->tBound, pFrom);
    pThis->pVtbl = g_00000001416D00A0;
    return pThis;
}
