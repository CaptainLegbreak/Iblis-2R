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

struct Message_1411765B0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
};

void sub_00000001411765B0(Message_1411765B0* pThis, const Message_1411765B0* pOther);   // 0x00000001411765B0

struct Value_14119D330
{
    void Assign(const Value_14119D330* pOther);   // 0x000000014119D330

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14110FA70
{
    unsigned long long nId;                 // 0x00
    Message_1411765B0 tObject;              // 0x08
    Value_14119D330 tValue;                 // 0x30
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
    Message_1411765B0* pMessage = &pTo->tObject;
    pMessage->pVtbl = g_00000001417CBF80;
    pMessage->pMetadata = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->n18 = 0;
    pMessage->n1C = 0;
    pMessage->n20 = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    sub_00000001411765B0(pMessage, &pFrom->tObject);
    Value_14119D330* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CE390;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->Assign(&pFrom->tValue);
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
