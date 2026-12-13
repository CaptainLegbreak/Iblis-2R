extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417E2220[];   // 0x00000001417E2220
extern void* g_00000001417BDCD8[];   // 0x00000001417BDCD8

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Value_1410F4EE0
{
    void Assign(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Other_1410F9860
{
    void Assign(const Other_1410F9860* pOther);   // 0x000000014122E490

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Bound_1410F9860
{
    Value_1410F4EE0 tValue;                 // 0x00
    Other_1410F9860 tOther;                       // 0x20
    unsigned long long nValue;              // 0x40
};

struct Callable_1410F9860
{
    void** pVtbl;                           // 0x00
    Bound_1410F9860 tBound;                       // 0x08
};

__forceinline void CopyBound_1410F9860(Bound_1410F9860* pTo, const Bound_1410F9860* pFrom)
{
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->Assign(&pFrom->tValue);
    Other_1410F9860* pOther = &pTo->tOther;
    pOther->pVtable = g_00000001417E2220;
    pOther->p08 = nullptr;
    pOther->p10 = nullptr;
    pOther->p18 = nullptr;
    pOther->Assign(&pFrom->tOther);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0(pCount, &pFrom->nValue);
}

// Copies the callable into pWhere: the bound tracked value, held value and value.
// 0x00000001410F9860
Callable_1410F9860* sub_00000001410F9860(const Callable_1410F9860* pThis, Callable_1410F9860* pWhere)
{
    const Bound_1410F9860* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_1410F9860(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BDCD8;
    return pWhere;
}
