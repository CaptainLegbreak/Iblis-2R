extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D1C58[];   // 0x00000001417D1C58
extern void* g_00000001417BD540[];   // 0x00000001417BD540
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Inner_1411BA1C0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    ProtoString_1413B9650* pText;           // 0x20

    void MergeFrom(const Inner_1411BA1C0* pFrom);   // 0x00000001411BA1C0
};

struct Bound_1410ECDF0
{
    Payload_1413832F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Inner_1411BA1C0 tInner;                 // 0x28
    void* pTail;                            // 0x50
};

struct Event_1410ECDF0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410ECDF0 tBound;                       // 0x10
};

__forceinline void CopyBound_1410ECDF0(Bound_1410ECDF0* pTo, const Bound_1410ECDF0* pFrom)
{
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    Inner_1411BA1C0* pInner = &pTo->tInner;
    pInner->pVtbl = g_00000001417D1C58;
    pInner->pMetadata = nullptr;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pInner->nCachedSize = 0;
    pInner->pText = pEmpty;
    pInner->p18 = nullptr;
    memset(pInner->aHasBits, 0, sizeof(pInner->aHasBits));
    pInner->MergeFrom(&pFrom->tInner);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the id, the inner value and a pointer.
// 0x00000001410ECDF0
Event_1410ECDF0* sub_00000001410ECDF0(const Event_1410ECDF0* pThis, Event_1410ECDF0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_1410ECDF0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BD540;
    return pWhere;
}
