extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3038[];   // 0x00000001416F3038
extern void* g_00000001416D0330[];   // 0x00000001416D0330

struct Message_14119C910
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

    void MergeFrom(const Message_14119C910* pFrom);   // 0x000000014119C910
};

struct Bound_1410710C0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Message_14119C910 tMessage;             // 0x28
    void* pTail;                            // 0x98
};

struct Event_1410710C0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410710C0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410710C0(Bound_1410710C0* pTo, const Bound_1410710C0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    Message_14119C910* pMessage = &pTo->tMessage;
    pMessage->pVtbl = g_00000001416F3038;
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

struct Source_1410710C0
{
    unsigned long long nId;                 // 0x00
    Bound_1410710C0 tBound;                 // 0x08
};

// Constructor from the bound values: copies the id, the counted value, the message and a pointer, then sets the final vtable.
// 0x00000001410710C0
Event_1410710C0* sub_00000001410710C0(Event_1410710C0* pEvent, const Source_1410710C0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_1410710C0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D0330;
    return pEvent;
}
