extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F1B08[];   // 0x00000001416F1B08
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416CFD90[];   // 0x00000001416CFD90

struct Message_000000014118C940
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                     // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
    void* f_28;                              // 0x28
    void* f_30;                              // 0x30

    void MergeFrom(const Message_000000014118C940& from);   // 0x000000014118C940
};

struct Message_00000001410F1350
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                     // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                                // 0x18
    char unk0x1C[0x30 - 0x1C];

    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Bound_141064BE0
{
    Payload_1410B91F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Message_000000014118C940 tFirst;               // 0x28
    Message_00000001410F1350 tSecond;              // 0x60
    void* pTail;                            // 0x90
};
struct Event_141064BE0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141064BE0 tBound;                 // 0x10
};
struct Source_141064BE0
{
    unsigned long long nId;                 // 0x00
    Bound_141064BE0 tBound;                 // 0x08
};

__forceinline void CopyBound_141064BE0(Bound_141064BE0* pTo, const Bound_141064BE0* pFrom)
{
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
    Message_000000014118C940* pMessage = &pTo->tFirst;
    pMessage->internal_metadata = nullptr;
    pMessage->pVtbl = g_00000001416F1B08;
    _ReadWriteBarrier();
    pMessage->p10 = nullptr;
    pMessage->f_18 = nullptr;
    pMessage->p20 = nullptr;
    pMessage->f_28 = nullptr;
    pMessage->f_30 = nullptr;
    pMessage->MergeFrom(pFrom->tFirst);
    Message_00000001410F1350* pSecond = &pTo->tSecond;
    pSecond->pVtbl = g_00000001416DE3E8;
    pSecond->internal_metadata = nullptr;
    pSecond->nCachedSize = 0;
    pSecond->f_18 = 0;
    memset(pSecond->has_bits, 0, sizeof(pSecond->has_bits));
    pSecond->MergeFrom(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, the payload, both messages and a pointer, then sets the final vtable.
// 0x0000000141064BE0
Event_141064BE0* sub_0000000141064BE0(Event_141064BE0* pEvent, const Source_141064BE0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141064BE0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416CFD90;
    return pEvent;
}

