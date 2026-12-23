unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
struct Message_141175800
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x20 - 0x1C];

    void MergeFrom(const Message_141175800* pFrom);   // 0x0000000141175800
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BFD18[];   // 0x00000001417BFD18

struct Bound_141122B70
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Payload_140C2D9A0 tFirst;               // 0x28
    char unk0x38[0x50 - 0x38];
    Message_141175800 tFirstValue;          // 0x50
    Payload_140C2D9A0 tSecond;              // 0x70
    char unk0x80[0x98 - 0x80];
    Message_141175800 tSecondValue;         // 0x98
    void* pTail;                            // 0xB8
};
struct Source_141122B70
{
    unsigned long long nId;                 // 0x00
    Bound_141122B70 tBound;                 // 0x08
};
struct Event141122B70
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141122B70 tBound;                 // 0x10
};

__forceinline void CopyValue_141122B70(Message_141175800* pTo, const Message_141175800* pFrom)
{
    pTo->pVtbl = g_00000001417CBD98;
    pTo->pMetadata = nullptr;
    pTo->nCachedSize = 0;
    pTo->n18 = 0;
    memset(pTo->aHasBits, 0, sizeof(pTo->aHasBits));
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_141122B70(Bound_141122B70* pTo, const Bound_141122B70* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    CopyValue_141122B70(&pTo->tFirstValue, &pFrom->tFirstValue);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    CopyValue_141122B70(&pTo->tSecondValue, &pFrom->tSecondValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the counted value, two payload and message pairs and a pointer, then sets the final vtable.
// 0x0000000141122B70
Event141122B70* sub_0000000141122B70(Event141122B70* pEvent, const Source_141122B70* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_141122B70(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BFD18;
    return pEvent;
}
