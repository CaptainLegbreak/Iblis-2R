extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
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

struct Bound_141068DA0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Inner_141135B00 tInner;                 // 0x28
    void* pTail;                            // 0x50
};

struct Event_141068DA0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141068DA0 tBound;                       // 0x10
};

__forceinline void CopyBound_141068DA0(Bound_141068DA0* pTo, const Bound_141068DA0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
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

struct Source_141068DA0
{
    unsigned long long nId;                 // 0x00
    Bound_141068DA0 tBound;                 // 0x08
};

// Constructor from the bound values: copies the id, the counted value, the inner message and a pointer, then sets the final vtable.
// 0x0000000141068DA0
Event_141068DA0* sub_0000000141068DA0(Event_141068DA0* pEvent, const Source_141068DA0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141068DA0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416CFF60;
    return pEvent;
}
