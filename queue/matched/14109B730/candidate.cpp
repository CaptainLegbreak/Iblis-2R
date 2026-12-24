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
struct Message_1410F2100
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    void MergeFrom(const Message_1410F2100* pFrom);   // 0x00000001410F2100
};
struct Member_14109A030
{
    void* aData[0x40 / 8];

    Member_14109A030(const Member_14109A030& other);   // 0x000000014109A030
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D2608[];   // 0x00000001416D2608

struct Bound_14109B730
{
    Member_14109A030 tMember;               // 0x00
    Payload_140BB2AB0 tFirst;               // 0x40
    char unk0x50[0x68 - 0x50];
    Message_1410F2100 tObject;              // 0x68
    Message_1410F1350 tValue;               // 0x90
    Payload_140BB2AB0 tSecond;              // 0xB0
    char unk0xC0[0xD8 - 0xC0];
    void* pTail;                            // 0xD8
};
struct Source_14109B730
{
    unsigned long long nId;                 // 0x00
    Bound_14109B730 tBound;                 // 0x08
};
struct Event14109B730
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14109B730 tBound;                 // 0x10
};

__forceinline void CopyBound_14109B730(Bound_14109B730* pTo, const Bound_14109B730* pFrom)
{
    new (&pTo->tMember) Member_14109A030(pFrom->tMember);
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    Message_1410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pMetadata = nullptr;
    pObject->nCachedSize = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    pObject->n20 = 0;
    memset(pObject->aHasBits, 0, sizeof(pObject->aHasBits));
    pObject->MergeFrom(&pFrom->tObject);
    Message_1410F1350* pValue = &pTo->tValue;
    pValue->pVtbl = g_00000001416DE3E8;
    pValue->pMetadata = nullptr;
    pValue->nCachedSize = 0;
    pValue->n18 = 0;
    memset(pValue->aHasBits, 0, sizeof(pValue->aHasBits));
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, a member, a payload, two messages, a second payload and a pointer, then sets the final vtable.
// 0x000000014109B730
Event14109B730* sub_000000014109B730(Event14109B730* pEvent, const Source_14109B730* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_14109B730(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2608;
    return pEvent;
}
