extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417BED18[];   // 0x00000001417BED18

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

struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0

    void** pVtbl;                           // 0x00
    void* internal_metadata;                     // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                                // 0x18
    int f_1c;                                // 0x1C
    int f_20;                                // 0x20
};


struct Message_000000014119D330
{
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330

    void** pVtable;                         // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14110FA70
{
    unsigned long long nId;                 // 0x00
    Message_00000001411765B0 tObject;              // 0x08
    Message_000000014119D330 tValue;                 // 0x30
    unsigned long long nValue;              // 0x58
    Payload_14113D830 tPayload;             // 0x60
};
struct Event14110FA70
{
    void** pVTable;                         // 0x00
    Bound_14110FA70 tBound;                 // 0x08
};

__forceinline void CopyBound_14110FA70(Bound_14110FA70* pTo, const Bound_14110FA70* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001411765B0* pMessage = &pTo->tObject;
    pMessage->pVtbl = g_00000001417CBF80;
    pMessage->internal_metadata = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->f_18 = 0;
    pMessage->f_1c = 0;
    pMessage->f_20 = 0;
    memset(pMessage->has_bits, 0, sizeof(pMessage->has_bits));
    pMessage->MergeFrom(pFrom->tObject);
    Message_000000014119D330* pValue = &pTo->tValue;
    pValue->internal_metadata = nullptr;
    pValue->pVtable = (void**)((const char*)g_00000001417CE390);
    _ReadWriteBarrier();
    pValue->p10 = nullptr;
    pValue->f_18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(pFrom->tValue);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the message, the held value and the payload, then sets the final vtable.
// 0x000000014110FA70
Event14110FA70* sub_000000014110FA70(Event14110FA70* pEvent, const Bound_14110FA70* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14110FA70(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BED18;
    return pEvent;
}


