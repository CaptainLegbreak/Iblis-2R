extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417DECE8[];   // 0x00000001417DECE8
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BD3E0[];   // 0x00000001417BD3E0

struct Message_0000000141211180
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                     // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
    void* f_28;                              // 0x28
    void* f_30;                              // 0x30

    void MergeFrom(const Message_0000000141211180& from);   // 0x0000000141211180
};

struct Message_0000000141175800
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                     // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                                // 0x18
    char unk0x1C[0x30 - 0x1C];

    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Bound_1410E8EB0
{
    Payload_14113D830 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Message_0000000141211180 tFirst;               // 0x28
    Message_0000000141175800 tSecond;              // 0x60
    void* pTail;                            // 0x90
};
struct Event_1410E8EB0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410E8EB0 tBound;                 // 0x10
};
struct Source_1410E8EB0
{
    unsigned long long nId;                 // 0x00
    Bound_1410E8EB0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410E8EB0(Bound_1410E8EB0* pTo, const Bound_1410E8EB0* pFrom)
{
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
    Message_0000000141211180* pMessage = &pTo->tFirst;
    pMessage->internal_metadata = nullptr;
    pMessage->pVtbl = g_00000001417DECE8;
    _ReadWriteBarrier();
    pMessage->p10 = nullptr;
    pMessage->f_18 = nullptr;
    pMessage->p20 = nullptr;
    pMessage->f_28 = nullptr;
    pMessage->f_30 = nullptr;
    pMessage->MergeFrom(pFrom->tFirst);
    Message_0000000141175800* pSecond = &pTo->tSecond;
    pSecond->pVtbl = g_00000001417CBD98;
    pSecond->internal_metadata = nullptr;
    pSecond->nCachedSize = 0;
    pSecond->f_18 = 0;
    memset(pSecond->has_bits, 0, sizeof(pSecond->has_bits));
    pSecond->MergeFrom(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, the payload, both messages and a pointer, then sets the final vtable.
// 0x00000001410E8EB0
Event_1410E8EB0* sub_00000001410E8EB0(Event_1410E8EB0* pEvent, const Source_1410E8EB0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410E8EB0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD3E0;
    return pEvent;
}

