struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140B4BD10(void* a0, void* a1, void* a2, int a3);   // 0x0000000140B4BD10

// From the verified 0x140AB29D0 unit: a metric callback; its third parameter is never read.
struct Callback_B2CA70{void*value;void(*function)(void*,void*,const char*);void*context;};
void sub_0000000140AB29D0(Callback_B2CA70*p,const char*text,void*,float ratio);   // 0x0000000140AB29D0

struct Stats_140ACA190
{
    char unk0x000[0x2A8];
    Callback_B2CA70 tCounter;       // 0x2A8
};

struct Manager_140ACA190
{
    Stats_140ACA190* pStats;        // 0x000
    char unk0x008[0x08];
    char tQueue[0x3F8];             // 0x010
    CRITICAL_SECTION tLock;         // 0x408
    char unk0x430[0x08];
    int nActive;                    // 0x438
};

void sub_0000000140ACD460(void* pQueue, int nId, int nStatus);   // 0x0000000140ACD460
void sub_0000000140ABBE50(Manager_140ACA190* pManager);   // 0x0000000140ABBE50

struct Download_140ACA190;

struct Listener_140ACA190
{
    virtual void Slot0();
    virtual void OnFinished(Download_140ACA190* pDownload, int nStatus);   // +0x08
};

struct Download_140ACA190
{
    char unk0x00[0x18];
    int nId;                        // 0x18
    char unk0x1C[0x04];
    Manager_140ACA190* pManager;    // 0x20
    char tUrl[0x18];                // 0x28
    Listener_140ACA190* pListener;  // 0x40
};

inline bool Succeeded_140ACA190(int nStatus)
{
    return nStatus == 200 || nStatus == 204 || nStatus == 206;
}

// A download has finished with nStatus (an HTTP code, or 0): count a failure, tell the manager, then the listener.
// 0x0000000140ACA190
void sub_0000000140ACA190(Download_140ACA190* pThis, int nStatus)
{
    if (!Succeeded_140ACA190(nStatus) && nStatus != 0)
    {
        char aText[0x21];
        sub_0000000140B4BD10(aText, (void*)0x21, pThis->tUrl, 16);
    }
    if (Manager_140ACA190* pManager = pThis->pManager)
    {
        if (!Succeeded_140ACA190(nStatus) && nStatus != 0)
            sub_0000000140AB29D0(&pManager->pStats->tCounter, "download.requests.failed", nullptr, 1.0f);
        EnterCriticalSection(&pManager->tLock);
        --pManager->nActive;
        sub_0000000140ACD460(pManager->tQueue, pThis->nId, nStatus);
        sub_0000000140ABBE50(pManager);
        LeaveCriticalSection(&pManager->tLock);
    }
    if (pThis->pListener)
        pThis->pListener->OnFinished(pThis, nStatus);
}
