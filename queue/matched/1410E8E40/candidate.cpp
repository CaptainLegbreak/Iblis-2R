struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BD3B0[];   // 0x00000001417BD3B0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_1410E8E40
{
    unsigned long long nId;                 // 0x00
    Value_1410F4EE0 tValue;                 // 0x08
    Payload_14113D830 tPayload;             // 0x28
};
struct Event1410E8E40
{
    void** pVTable;                         // 0x00
    Bound_1410E8E40 tBound;                 // 0x08
};

__forceinline void CopyBound_1410E8E40(Bound_1410E8E40* pTo, const Bound_1410E8E40* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the held value and the payload, then sets the final vtable.
// 0x00000001410E8E40
Event1410E8E40* sub_00000001410E8E40(Event1410E8E40* pEvent, const Bound_1410E8E40* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_1410E8E40(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BD3B0;
    return pEvent;
}
