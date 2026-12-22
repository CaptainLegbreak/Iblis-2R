struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BFC18[];   // 0x00000001417BFC18

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_141122A60
{
    Payload_14113D830 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140C2D9A0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    Value_1410F4EE0 tValue;                 // 0x50
    void* pTail;                            // 0x70
};
struct Source_141122A60
{
    unsigned long long nId;                 // 0x00
    Bound_141122A60 tBound;                 // 0x08
};
struct Event141122A60
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141122A60 tBound;                 // 0x10
};

__forceinline void CopyBound_141122A60(Bound_141122A60* pTo, const Bound_141122A60* pFrom)
{
    new (&pTo->tFirst) Payload_14113D830(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, two payloads, the held value and a pointer, then sets the final vtable.
// 0x0000000141122A60
Event141122A60* sub_0000000141122A60(Event141122A60* pEvent, const Source_141122A60* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_141122A60(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BFC18;
    return pEvent;
}
