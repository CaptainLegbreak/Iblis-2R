extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D1C58[];   // 0x00000001417D1C58
extern void* g_00000001417BD640[];   // 0x00000001417BD640
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Inner_1411BA1C0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    ProtoString_1413B9650* pText;           // 0x20
    char unk0x28[0x30 - 0x28];

    void MergeFrom(const Inner_1411BA1C0* pFrom);   // 0x00000001411BA1C0
};

struct Bound_1410ECD40
{
    Inner_1411BA1C0 tInner;                 // 0x00
    void* pTail;                            // 0x30
};

struct Event_1410ECD40
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410ECD40 tBound;                       // 0x10
};

__forceinline void CopyBound_1410ECD40(Bound_1410ECD40* pTo, const Bound_1410ECD40* pFrom)
{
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
// 0x00000001410ECD40
Event_1410ECD40* sub_00000001410ECD40(const Event_1410ECD40* pThis, Event_1410ECD40* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_1410ECD40(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BD640;
    return pWhere;
}
