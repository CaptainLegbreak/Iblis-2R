unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
struct Message_1410F1350
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x20 - 0x1C];

    void MergeFrom(const Message_1410F1350* pFrom);   // 0x00000001410F1350
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D2718[];   // 0x00000001416D2718

struct Bound_14109E440
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Payload_140BB2AB0 tFirst;               // 0x28
    char unk0x38[0x50 - 0x38];
    Message_1410F1350 tFirstValue;          // 0x50
    Payload_140BB2AB0 tSecond;              // 0x70
    char unk0x80[0x98 - 0x80];
    Message_1410F1350 tSecondValue;         // 0x98
    void* pTail;                            // 0xB8
};
struct Source_14109E440
{
    unsigned long long nId;                 // 0x00
    Bound_14109E440 tBound;                 // 0x08
};
struct Event14109E440
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14109E440 tBound;                 // 0x10
};

__forceinline void CopyValue_14109E440(Message_1410F1350* pTo, const Message_1410F1350* pFrom)
{
    pTo->pVtbl = g_00000001416DE3E8;
    pTo->pMetadata = nullptr;
    pTo->nCachedSize = 0;
    pTo->n18 = 0;
    memset(pTo->aHasBits, 0, sizeof(pTo->aHasBits));
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_14109E440(Bound_14109E440* pTo, const Bound_14109E440* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    CopyValue_14109E440(&pTo->tFirstValue, &pFrom->tFirstValue);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    CopyValue_14109E440(&pTo->tSecondValue, &pFrom->tSecondValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the counted value, two payload and message pairs and a pointer, then sets the final vtable.
// 0x000000014109E440
Event14109E440* sub_000000014109E440(Event14109E440* pEvent, const Source_14109E440* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_14109E440(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2718;
    return pEvent;
}
