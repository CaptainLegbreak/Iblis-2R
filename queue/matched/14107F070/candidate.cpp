struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416E5410[];   // 0x00000001416E5410
extern void* g_00000001416D1010[];   // 0x00000001416D1010

struct Value_14113F570
{
    void MergeFrom(const Value_14113F570* pOther);   // 0x000000014113F570

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
};

struct Bound_14107F070
{
    Payload_1410B91F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Value_14113F570 tValue;                 // 0x28
    char unk0x70[0x80 - 0x70];
    void* pTail;                            // 0x80
};
struct Source_14107F070
{
    unsigned long long nId;                 // 0x00
    Bound_14107F070 tBound;                 // 0x08
};
struct Event14107F070
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14107F070 tBound;                 // 0x10
};

__forceinline void CopyBound_14107F070(Bound_14107F070* pTo, const Bound_14107F070* pFrom)
{
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
    Value_14113F570* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416E5410;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p30 = nullptr;
    pValue->p38 = nullptr;
    pValue->n40 = 0;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the payload, the held value and a pointer, then sets the final vtable.
// 0x000000014107F070
Event14107F070* sub_000000014107F070(Event14107F070* pEvent, const Source_14107F070* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_14107F070(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D1010;
    return pEvent;
}
