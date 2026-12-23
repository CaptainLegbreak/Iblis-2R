extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E06F0[];   // 0x00000001417E06F0
extern void* g_00000001417BD710[];   // 0x00000001417BD710

struct Message_141221180
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[2];                   // 0x10
    int nCachedSize;                        // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    int n58;                                // 0x58
    void* p60;                              // 0x60
    char unk0x68[0x70 - 0x68];

    void MergeFrom(const Message_141221180* pFrom);   // 0x0000000141221180
};

struct Bound_1410F5430
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Message_141221180 tMessage;             // 0x28
    void* pTail;                            // 0x98
};

struct Event_1410F5430
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410F5430 tBound;                 // 0x10
};

__forceinline void CopyBound_1410F5430(Bound_1410F5430* pTo, const Bound_1410F5430* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    Message_141221180* pMessage = &pTo->tMessage;
    pMessage->pVtbl = g_00000001417E06F0;
    pMessage->pMetadata = nullptr;
    pMessage->p20 = nullptr;
    pMessage->p28 = nullptr;
    pMessage->n30 = 0;
    pMessage->p38 = nullptr;
    pMessage->p40 = nullptr;
    pMessage->p48 = nullptr;
    pMessage->p50 = nullptr;
    pMessage->n58 = 0;
    pMessage->aHasBits[0] = 0;
    pMessage->aHasBits[1] = 0;
    pMessage->nCachedSize = 0;
    pMessage->n1C = 0;
    memset(&pMessage->p60, 0, sizeof(pMessage->p60));
    pMessage->MergeFrom(&pFrom->tMessage);
    pTo->pTail = pFrom->pTail;
}

struct Source_1410F5430
{
    unsigned long long nId;                 // 0x00
    Bound_1410F5430 tBound;                 // 0x08
};

// Constructor from the bound values: copies the id, the counted value, the message and a pointer, then sets the final vtable.
// 0x00000001410F5430
Event_1410F5430* sub_00000001410F5430(Event_1410F5430* pEvent, const Source_1410F5430* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410F5430(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD710;
    return pEvent;
}
