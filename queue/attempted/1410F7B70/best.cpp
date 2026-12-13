extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDB80[];   // 0x00000001417BDE90

struct Value_141224340
{
    void Assign(const Value_141224340* pOther);   // 0x0000000141224340

    void** pVtable;                         // 0x00
    void* pData;                            // 0x08
    int nFlags;                             // 0x10
    int nFirst;                             // 0x14
    int nSecond;                            // 0x18
    int nThird;                             // 0x1C
    unsigned int nTag;                      // 0x20  'SUne'
};

struct Bound_1410F7B70
{
    Value_141224340 tValue;                 // 0x00
    char unk0x28[0x38 - 0x28];
    void* pTail;                            // 0x38
};
struct Callable_1410F7B70
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410F7B70 tBound;                 // 0x10
};

__forceinline void CopyBound_1410F7B70(Bound_1410F7B70* pTo, const Bound_1410F7B70* pFrom)
{
    Value_141224340* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E0FB0;
    pValue->nFirst = 0;
    pValue->pData = nullptr;
    pValue->nFlags = 0;
    pValue->nTag = 0x656E5553;
    pValue->nThird = 0;
    pValue->nSecond = 0;
    pValue->Assign(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound held value (starting empty with its tag) and tail pointer.
// 0x00000001410F7B70
Callable_1410F7B70* sub_00000001410F7B70(const Callable_1410F7B70* pThis, Callable_1410F7B70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410F7B70(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BDB80;
    return pWhere;
}
