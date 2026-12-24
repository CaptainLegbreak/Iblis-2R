struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D26A8[];   // 0x00000001416D26A8

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_14109E330
{
    Payload_1410B91F0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140BB2AB0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    Value_141070BA0 tValue;                 // 0x50
    void* pTail;                            // 0x70
};
struct Source_14109E330
{
    unsigned long long nId;                 // 0x00
    Bound_14109E330 tBound;                 // 0x08
};
struct Event14109E330
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14109E330 tBound;                 // 0x10
};

__forceinline void CopyBound_14109E330(Bound_14109E330* pTo, const Bound_14109E330* pFrom)
{
    new (&pTo->tFirst) Payload_1410B91F0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, two payloads, the held value and a pointer, then sets the final vtable.
// 0x000000014109E330
Event14109E330* sub_000000014109E330(Event14109E330* pEvent, const Source_14109E330* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_14109E330(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D26A8;
    return pEvent;
}
