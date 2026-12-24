extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

struct Bound_1410649E0
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Message_000000014118C940 tFirst;               // 0x28
    Message_00000001410F1350 tSecond;              // 0x60
    void* pTail;                            // 0x90
};
struct Event_1410649E0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410649E0 tBound;                 // 0x10
};
struct Source_1410649E0
{
    unsigned long long nId;                 // 0x00
    Bound_1410649E0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410649E0(Bound_1410649E0* pTo, const Bound_1410649E0* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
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

// Copies the callable into pWhere: the id, the payload, both messages and a pointer, then sets the final vtable.
// 0x00000001410649E0
Event_1410649E0* sub_00000001410649E0(const Event_1410649E0* pThis, Event_1410649E0* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_1410649E0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416CFD90;
    return pWhere;
}
