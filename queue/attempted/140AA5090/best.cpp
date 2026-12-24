#include <intrin.h>

extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* pAttributes, int bManualReset, int bInitialState, const char* szName);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* hThread, int nPriority);

struct sub_0000000140B4CD70_Callback;
using sub_0000000140B4CD70_Function=void(*)(void*,sub_0000000140B4CD70_Callback*);
struct sub_0000000140B4CD70_Callback {void* pUnk0x00;sub_0000000140B4CD70_Function pfnCall;void* pContext;};
int sub_0000000140B4CD90(sub_0000000140B4CD70_Callback* p,sub_0000000140B4CD70_Function fn,void* context,unsigned stackSize); // 0x0000000140B4CD90
bool sub_0000000140B52C50(void* pUnused, ...);   // 0x0000000140B52C50
// iblis: differs the caller tests the result of the tail-called report function
[[noreturn]] void sub_0000000140B55910();   // 0x0000000140B55910
// iblis: differs the fatal error handler never returns, so the caller ends in int3

void sub_0000000140AA4080(void* pUnused, sub_0000000140B4CD70_Callback* pThread);   // 0x0000000140AA4080
void sub_000000014152FB40();   // 0x000000014152FB40

#define THREAD_PRIORITY_ABOVE_NORMAL 1

struct Worker_140AA5090;
void sub_0000000140AA51C0(Worker_140AA5090* pWorker);   // 0x0000000140AA51C0

struct ListLink_140AA5090
{
    ListLink_140AA5090* pNext;              // 0x00
    unsigned long long nPrevTagged;         // 0x08: the previous link with bit 0 set
};

// A background worker: a request buffer, its lock and thread, a wake-up event and a pending list.
struct Worker_140AA5090
{
    char aBuffer[0x1400];                   // 0x0000
    void* tLock;                            // 0x1400 (SRWLOCK)
    sub_0000000140B4CD70_Callback tThread;  // 0x1408
    void* hEvent;                           // 0x1420
    void* tPendingLock;                     // 0x1428 (SRWLOCK)
    int nPending;                           // 0x1430
    ListLink_140AA5090 tPending;            // 0x1438

    Worker_140AA5090()
    {
        InitializeSRWLock(&tLock);
        // volatile is non-original: keeps the three stores ahead of CreateEventA's arguments
        *(void* volatile*)&tThread.pUnk0x00 = nullptr;
        *(sub_0000000140B4CD70_Function volatile*)&tThread.pfnCall = nullptr;
        *(void* volatile*)&tThread.pContext = nullptr;
        hEvent = CreateEventA(nullptr, 0, 0, nullptr);
        if (!hEvent)
        {
            bool bUnused = false;
            if (sub_0000000140B52C50(&bUnused))
                __debugbreak();
            sub_0000000140B55910();
        }
        InitializeSRWLock(&tPendingLock);
        nPending = 0;
        tPending.pNext = &tPending;
        tPending.nPrevTagged = (unsigned long long)&tPending | 1;
        sub_0000000140AA51C0(this);
        sub_0000000140B4CD90(&tThread, sub_0000000140AA4080, nullptr, 0);
        SetThreadPriority(tThread.pUnk0x00, THREAD_PRIORITY_ABOVE_NORMAL);
        atexit(sub_000000014152FB40);
    }
};

// Returns the lazily constructed worker singleton.
// 0x0000000140AA5090
Worker_140AA5090* sub_0000000140AA5090()
{
    static Worker_140AA5090 s_tWorker;
    return &s_tWorker;
}
