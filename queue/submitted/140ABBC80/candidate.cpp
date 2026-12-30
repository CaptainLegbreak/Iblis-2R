// iblis: tls:exe
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCounter);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Set while this thread runs the queue and holds its lock; static, since the original reads it past stores through
// pointers.
static thread_local bool t_bInQueue;

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Link_140ABBC80
{
    Link_140ABBC80* pNext;                  // 0x00
    Link_140ABBC80* pPrevious;              // 0x08

    void Unlink()
    {
        pPrevious->pNext = pNext;
        pNext->pPrevious = pPrevious;
    }
    // Takes t out of the list it is in and puts it at the end of this one.
    void PushBack(Link_140ABBC80& t)
    {
        t.Unlink();
        t.pPrevious = pPrevious;
        t.pNext = this;
        pPrevious = &t;
        t.pPrevious->pNext = &t;
    }
};

// One download that waits for its turn.
struct Request_140ABBC80
{
    unsigned long long nQueued;             // 0x00: when it was queued, in nanoseconds
    Link_140ABBC80 tLink;                   // 0x08
};

struct Random_140ABBC80
{
    unsigned int nState;                    // 0x00

    unsigned int Next()
    {
        unsigned int n = nState;
        n ^= n << 13;
        n ^= n >> 17;
        n ^= n << 5;
        nState = n;
        return n;
    }
};

struct Downloads_140ABBC80;
void sub_0000000140ABBE50(Downloads_140ABBC80* pDownloads);   // 0x0000000140ABBE50
extern const int g_000000014157A9FC;   // 0x000000014157A9FC
void sub_0000000140ACA190(void* pTarget, int nValue);   // 0x0000000140ACA190
// iblis: differs the caller loads rcx and edx just before the tail jump, so the callee takes a pointer and an int

struct Downloads_140ABBC80
{
    char pad_0000[0x3F8];
    Link_140ABBC80 tWaiting;                // 0x3F8
    char aLock[0x28];                       // 0x408
    Random_140ABBC80 tRandom;               // 0x430
    unsigned int nMaximum;                  // 0x434
    unsigned int nRunning;                  // 0x438
    bool bEnabled;                          // 0x43C

    void Lock()
    {
        if (!(t_bInQueue > 0))
            EnterCriticalSection(aLock);
    }
    void Unlock()
    {
        if (!(t_bInQueue > 0))
        {
            sub_0000000140ABBE50(this);
            LeaveCriticalSection(aLock);
        }
    }
};

inline void SetTime(Request_140ABBC80* p, const unsigned long long& n) { p->nQueued = n; }

// Queues a download, noting the time, and starts what may run now; reports it as cancelled when downloads are off.
// 0x0000000140ABBC80
void sub_0000000140ABBC80(Downloads_140ABBC80* pThis, Request_140ABBC80* pRequest)
{
    if (!pThis->bEnabled)
    {
        sub_0000000140ACA190(pRequest, g_000000014157A9FC);
        return;
    }
    pThis->Lock();
    pThis->tRandom.Next();
    unsigned long long* const pQueued = &pRequest->nQueued;
    *pQueued = TIME_GetNanoseconds();
    pThis->tWaiting.PushBack(pRequest->tLink);
    pThis->Unlock();
}
