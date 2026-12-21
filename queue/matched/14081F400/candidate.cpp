struct CRITICAL_SECTION_14081F400
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14081F400* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14081F400* pCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern "C" long long _InterlockedExchangeAdd64(long long volatile* pAddend, long long nValue);
#pragma intrinsic(_InterlockedExchangeAdd64)

struct Packet_14081F400
{
    char unk0x00[0x10];
    unsigned int nSize;                         // 0x10
};

struct Connection_14081F400;

struct Handler_14081F400
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void OnPacket(Connection_14081F400* pConnection, Packet_14081F400* pPacket, void* pContext) = 0;
};

struct Connection_14081F400
{
    char unk0x00[0x30];
    Handler_14081F400* pHandler;                // 0x30
    char unk0x38[0xC0 - 0x38];
    CRITICAL_SECTION_14081F400 tHandlerLock;    // 0xC0
    int nHandlerDepth;                          // 0xE8
    char unk0xEC[0xF0 - 0xEC];
    unsigned long long nHandlerThread;          // 0xF0
    Handler_14081F400* pNextHandler;            // 0xF8
    char unk0x100[0x248 - 0x100];
    CRITICAL_SECTION_14081F400 tLock;           // 0x248
    char unk0x270[0x2D0 - 0x270];
    long long volatile nBytesReceived;          // 0x2D0
    char unk0x2D8[0x2E8 - 0x2D8];
    long long volatile nPacketsReceived;        // 0x2E8
};

struct Stats_14081F400
{
    char unk0x000[0x828];
    long long volatile nBytesReceived;          // 0x828
    char unk0x830[0x840 - 0x830];
    long long volatile nPacketsReceived;        // 0x840
};

struct Network_1407C0350
{
    char unk0x00[0x10];
    void* pClient;                              // 0x10
};

extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290

// 0x000000014081F400
void sub_000000014081F400(Connection_14081F400* pThis, Packet_14081F400* pPacket, void* pContext)
{
    unsigned int nSize = pPacket->nSize;
    _InterlockedExchangeAdd64(&pThis->nBytesReceived, nSize);
    Stats_14081F400* pStats = (Stats_14081F400*)g_0000000141DEA290->pClient;
    if (pStats)
        _InterlockedExchangeAdd64(&pStats->nBytesReceived, nSize);
    _InterlockedExchangeAdd64(&pThis->nPacketsReceived, 1);
    pStats = (Stats_14081F400*)g_0000000141DEA290->pClient;
    if (pStats)
        _InterlockedExchangeAdd64(&pStats->nPacketsReceived, 1);

    EnterCriticalSection(&pThis->tHandlerLock);
    ++pThis->nHandlerDepth;
    pThis->nHandlerThread = GetCurrentThreadId();
    LeaveCriticalSection(&pThis->tHandlerLock);

    Handler_14081F400* pHandler = pThis->pHandler;
    if (pHandler)
    {
        LeaveCriticalSection(&pThis->tLock);
        pHandler->OnPacket(pThis, pPacket, pContext);
        EnterCriticalSection(&pThis->tLock);
    }

    EnterCriticalSection(&pThis->tHandlerLock);
    --pThis->nHandlerDepth;
    if (pThis->pNextHandler)
    {
        pThis->pHandler = pThis->pNextHandler;
        pThis->pNextHandler = nullptr;
    }
    LeaveCriticalSection(&pThis->tHandlerLock);
}
