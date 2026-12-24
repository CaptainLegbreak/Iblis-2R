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

struct Bound_1410ED130
{
    Inner_1411BA1C0 tInner;                 // 0x00
    void* pTail;                            // 0x30
};
struct Source_1410ED130
{
    unsigned long long nId;                 // 0x00
    Bound_1410ED130 tBound;                       // 0x08
};
struct Event_1410ED130
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410ED130 tBound;                       // 0x10
};

__forceinline void CopyBound_1410ED130(Bound_1410ED130* pTo, const Bound_1410ED130* pFrom)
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

// Constructor from the source: copies the id, the inner value and a pointer, then sets the final vtable.
// 0x00000001410ED130
Event_1410ED130* sub_00000001410ED130(Event_1410ED130* pEvent, const Source_1410ED130* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410ED130(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD640;
    return pEvent;
}
