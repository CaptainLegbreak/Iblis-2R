// Copies a tracked-value holder into caller-provided storage.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D03C0[];   // 0x00000001416D03C0

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Holder_141070BA0
{
    Holder_141070BA0* CloneInto(Holder_141070BA0* pDest) const;

    void** pVtable;
    Value_141070BA0 tValue;
};

// 0x0000000141070BA0
Holder_141070BA0* Holder_141070BA0::CloneInto(Holder_141070BA0* pDest) const
{
    pDest->pVtable = g_000000014162B7F8;
    Value_141070BA0* pValue = &pDest->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&tValue);
    pDest->pVtable = g_00000001416D03C0;
    return pDest;
}
