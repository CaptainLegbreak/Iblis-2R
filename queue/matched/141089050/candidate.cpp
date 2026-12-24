extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern void* g_00000001416D1560[];   // 0x00000001416D1560

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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

struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100

    void** pVtbl;                           // 0x00
    void* internal_metadata;                        // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                                // 0x18
    int n1C;                                // 0x1C
    int f_20;                                // 0x20
};


struct Message_0000000141118C70
{
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70

    void** pVtable;                         // 0x00
    void* internal_metadata;                              // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_141089050
{
    unsigned long long nId;                 // 0x00
    Message_00000001410F2100 tObject;              // 0x08
    Message_0000000141118C70 tValue;                 // 0x30
    unsigned long long nValue;              // 0x58
    Payload_1412F4B00 tPayload;             // 0x60
};
struct Event141089050
{
    void** pVTable;                         // 0x00
    Bound_141089050 tBound;                 // 0x08
};

__forceinline void CopyBound_141089050(Bound_141089050* pTo, const Bound_141089050* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001410F2100* pMessage = &pTo->tObject;
    pMessage->pVtbl = g_00000001416DE220;
    pMessage->internal_metadata = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->f_18 = 0;
    pMessage->n1C = 0;
    pMessage->f_20 = 0;
    memset(pMessage->has_bits, 0, sizeof(pMessage->has_bits));
    pMessage->MergeFrom(pFrom->tObject);
    Message_0000000141118C70* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416E0F88;
    pValue->internal_metadata = nullptr;
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(pValue->p10) volatile*)&pValue->p10 = nullptr;
    pValue->f_18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(pFrom->tValue);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
}

// Copies the callable into pWhere: the id, the message, the held value and the payload, then sets the final vtable.
// 0x0000000141089050
Event141089050* sub_0000000141089050(const Event141089050* pThis, Event141089050* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_141089050(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D1560;
    return pWhere;
}
