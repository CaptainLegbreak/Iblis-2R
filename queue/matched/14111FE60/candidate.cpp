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
struct Message_1411765B0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1411765B0* pFrom);   // 0x00000001411765B0
};
struct Member_14111E760
{
    void* aData[0x40 / 8];

    Member_14111E760(const Member_14111E760& other);   // 0x000000014111E760
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BFBB8[];   // 0x00000001417BFBB8

struct Bound_14111FE60
{
    Member_14111E760 tMember;               // 0x00
    Payload_140C2D9A0 tFirst;               // 0x40
    char unk0x50[0x68 - 0x50];
    Message_1411765B0 tObject;              // 0x68
    Message_141175800 tValue;               // 0x90
    Payload_140C2D9A0 tSecond;              // 0xB0
    char unk0xC0[0xD8 - 0xC0];
    void* pTail;                            // 0xD8
};
struct Source_14111FE60
{
    unsigned long long nId;                 // 0x00
    Bound_14111FE60 tBound;                 // 0x08
};
struct Event14111FE60
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14111FE60 tBound;                 // 0x10
};

__forceinline void CopyBound_14111FE60(Bound_14111FE60* pTo, const Bound_14111FE60* pFrom)
{
    new (&pTo->tMember) Member_14111E760(pFrom->tMember);
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    Message_1411765B0* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pMetadata = nullptr;
    pObject->nCachedSize = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    pObject->n20 = 0;
    memset(pObject->aHasBits, 0, sizeof(pObject->aHasBits));
    pObject->MergeFrom(&pFrom->tObject);
    Message_141175800* pValue = &pTo->tValue;
    pValue->pVtbl = g_00000001417CBD98;
    pValue->pMetadata = nullptr;
    pValue->nCachedSize = 0;
    pValue->n18 = 0;
    memset(pValue->aHasBits, 0, sizeof(pValue->aHasBits));
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, a member, a payload, two messages, a second payload and a pointer, then sets the final vtable.
// 0x000000014111FE60
Event14111FE60* sub_000000014111FE60(Event14111FE60* pEvent, const Source_14111FE60* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_14111FE60(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BFBB8;
    return pEvent;
}
