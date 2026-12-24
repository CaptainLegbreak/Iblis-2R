extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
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

struct Bound_1410ED080
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Inner_1411BA1C0 tInner;                 // 0x28
    void* pTail;                            // 0x50
};

struct Event_1410ED080
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410ED080 tBound;                       // 0x10
};

__forceinline void CopyBound_1410ED080(Bound_1410ED080* pTo, const Bound_1410ED080* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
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

struct Source_1410ED080
{
    unsigned long long nId;                 // 0x00
    Bound_1410ED080 tBound;                 // 0x08
};

// Constructor from the bound values: copies the id, the counted value, the inner message and a pointer, then sets the final vtable.
// 0x00000001410ED080
Event_1410ED080* sub_00000001410ED080(Event_1410ED080* pEvent, const Source_1410ED080* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410ED080(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD540;
    return pEvent;
}
