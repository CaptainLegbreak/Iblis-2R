extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416E4668[];   // 0x00000001416E4668
extern void* g_00000001416CFF60[];   // 0x00000001416CFF60
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Inner_141135B00
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    ProtoString_14132B2C0* pText;           // 0x20

    void MergeFrom(const Inner_141135B00* pFrom);   // 0x0000000141135B00
};

struct Bound_141068B10
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Inner_141135B00 tInner;                 // 0x28
    void* pTail;                            // 0x50
};

struct Event_141068B10
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141068B10 tBound;                       // 0x10
};

__forceinline void CopyBound_141068B10(Bound_141068B10* pTo, const Bound_141068B10* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    Inner_141135B00* pInner = &pTo->tInner;
    pInner->pVtbl = g_00000001416E4668;
    pInner->pMetadata = nullptr;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pInner->nCachedSize = 0;
    pInner->pText = pEmpty;
    pInner->p18 = nullptr;
    memset(pInner->aHasBits, 0, sizeof(pInner->aHasBits));
    pInner->MergeFrom(&pFrom->tInner);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the id, the inner value and a pointer.
// 0x0000000141068B10
Event_141068B10* sub_0000000141068B10(const Event_141068B10* pThis, Event_141068B10* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_141068B10(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416CFF60;
    return pWhere;
}
