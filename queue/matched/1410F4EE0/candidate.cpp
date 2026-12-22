// Copies a tracked-value holder into caller-provided storage.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BD740[];   // 0x00000001417BD740

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Holder_1410F4EE0
{
    Holder_1410F4EE0* CloneInto(Holder_1410F4EE0* pDest) const;

    void** pVtable;
    Value_1410F4EE0 tValue;
};

// 0x00000001410F4EE0
Holder_1410F4EE0* Holder_1410F4EE0::CloneInto(Holder_1410F4EE0* pDest) const
{
    pDest->pVtable = g_0000000141717548;
    Value_1410F4EE0* pValue = &pDest->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&tValue);
    pDest->pVtable = g_00000001417BD740;
    return pDest;
}
