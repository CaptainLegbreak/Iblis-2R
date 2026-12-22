struct Callback_140B29B00;
struct AsyncOp_140B29B00;
void sub_0000000140B29B00(Callback_140B29B00* pCallback, AsyncOp_140B29B00* pOp, void* pResult);   // 0x0000000140B29B00

typedef void (*Completion_140B29D10)(Callback_140B29B00* pCallback, AsyncOp_140B29B00* pOp, void* pResult);

void* sub_0000000140B2DA50(void* pTracker, void* pStorage, void* pKey, int nOffset, int nSize,
                           Completion_140B29D10 pfnCompletion, Callback_140B29B00* pCallback, unsigned char nPriority,
                           int nFlags);   // 0x0000000140B2DA50

struct Instance_140B29D10
{
    char unk0x000[0x08];
    void* pStorage;                         // 0x008
    char unk0x010[0x130 - 0x10];
    bool bSynchronous;                      // 0x130
    char unk0x131[7];
    void* pTracker;                         // 0x138
    char unk0x140[8];
    unsigned long long nOffset;             // 0x148
};

struct Request_140B29D10
{
    void* pOp;                              // 0x00
    unsigned long long nSize;               // 0x08
};

// Starts an async tact read of nSize bytes at the instance's running offset, which then moves past them. Priority 0
// maps to 0, 2 to 2 and anything else to 1; the completion reports to the callback when there is one.
// 0x0000000140B29D10
Request_140B29D10* sub_0000000140B29D10(Instance_140B29D10* pThis, Request_140B29D10* pResult, void* pKey,
                                        unsigned long long nSize, int nPriority, Callback_140B29B00* pCallback)
{
    int nFlags = !pThis->bSynchronous ? 4 : 0;
    unsigned char nLevel;
    switch (nPriority)
    {
    case 0:
        nLevel = 0;
        break;
    case 1:
        nLevel = 1;
        break;
    case 2:
        nLevel = 2;
        break;
    default:
        nLevel = 1;
        break;
    }
    void* pOp = sub_0000000140B2DA50(pThis->pTracker, pThis->pStorage, pKey, (int)pThis->nOffset, (int)nSize,
                                     pCallback ? sub_0000000140B29B00 : nullptr, pCallback, nLevel, nFlags);
    pThis->nOffset += nSize;
    pResult->pOp = pOp;
    pResult->nSize = nSize;
    return pResult;
}
