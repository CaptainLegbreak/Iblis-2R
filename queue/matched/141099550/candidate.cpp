extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D1C70[];   // 0x00000001416D1C70

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_141099550
{
    Value_141070BA0 tValue;                 // 0x00
    char unk0x20[0x28 - 0x20];
    void* pTail;                            // 0x28
};
struct Source14111DC80
{
    unsigned long long nId;                 // 0x00
    Bound_141099550 tBound;                 // 0x08
};
struct Event141099550
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141099550 tBound;                 // 0x10
};

__forceinline void CopyBound_141099550(Bound_141099550* pTo, const Bound_141099550* pFrom)
{
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound held value and tail pointer, then sets the final vtable.
// 0x0000000141099550
Event141099550* sub_0000000141099550(Event141099550* pEvent, const Source14111DC80* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141099550(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D1C70;
    return pEvent;
}
