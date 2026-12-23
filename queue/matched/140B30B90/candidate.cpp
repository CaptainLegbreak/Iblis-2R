#include <string.h>

typedef void* HANDLE;
extern "C" unsigned long long __cdecl _beginthreadex(void* pSecurity, unsigned int nStackSize, unsigned int(__stdcall* pfStart)(void*), void* pArgument, unsigned int nFlags, unsigned int* pThreadId);
extern "C" int* __cdecl _errno();
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)
extern "C" __declspec(dllimport) unsigned int __stdcall ResumeThread(HANDLE hThread);
extern "C" __declspec(dllimport) HANDLE __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) HANDLE __stdcall GetCurrentThread();
extern "C" __declspec(dllimport) int __stdcall GetProcessAffinityMask(HANDLE hProcess, unsigned long long* pProcessMask, unsigned long long* pSystemMask);
extern "C" __declspec(dllimport) unsigned long long __stdcall SetThreadAffinityMask(HANDLE hThread, unsigned long long nMask);
extern "C" __declspec(dllimport) int __stdcall GetThreadPriority(HANDLE hThread);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(HANDLE hThread, int nPriority);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B30B90
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B30B90(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B30B90(char* szMessage, unsigned long long nSize, const SystemError_140B30B90& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B30B90(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B30B90(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B30B90(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B30B90(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct
extern const int g_0000000141789078[];   // 0x0000000141789078

struct Thread_140B30B90;
typedef void (*ThreadFunction_140B30B90)(void* pContext, Thread_140B30B90* pThread);
unsigned int __stdcall sub_0000000140BC71E0(void* pArg);   // 0x0000000140BC71E0
// iblis: differs passed to _beginthreadex as a thread start address
void sub_0000000140B30F90(void* pContext, Thread_140B30B90* pThread);   // 0x0000000140B30F90

// The function a thread is to run, handed over between threads.
struct ThreadCall_140B30B90
{
    ThreadFunction_140B30B90 volatile pfRun;   // 0x00
    void* volatile pContext;            // 0x08

    void Clear()
    {
        pfRun = nullptr;
        pContext = nullptr;
    }
};

// A thread with the function it runs; the thread clears the function when it takes it.
struct Thread_140B30B90
{
    HANDLE hThread;                     // 0x00
    ThreadCall_140B30B90 tCall;         // 0x08

    void Init()
    {
        tCall.Clear();
        hThread = nullptr;
        tCall.Clear();   // the image clears it twice
    }

    SystemError_140B30B90 Start(ThreadFunction_140B30B90 pfRunNew, void* pContextNew)
    {
        const unsigned long long nThread = _beginthreadex(nullptr, 0, sub_0000000140BC71E0, this, 4, nullptr);
        if (!nThread)
        {
            const SystemError_140B30B90 tError = { (unsigned int)*_errno() };
            return tError;
        }
        hThread = (HANDLE)nThread;
        while (tCall.pfRun)
            _mm_pause();
        tCall.pfRun = pfRunNew;
        tCall.pContext = pContextNew;
        ResumeThread(hThread);
        return (*(const SystemError_140B30B90*)&g_000000014165C98C);
    }
};

struct Threads_140B30B90
{
    void* pAllocator;                   // 0x00
    Thread_140B30B90* pData;            // 0x08
    unsigned int nCount;                // 0x10
    unsigned int nCapacity;             // 0x14

    Thread_140B30B90& Add();
};
void sub_0000000140B310E0(Threads_140B30B90* pThreads, unsigned int nCapacity);   // 0x0000000140B310E0

inline Thread_140B30B90& Threads_140B30B90::Add()
{
    if (nCount == nCapacity)
        sub_0000000140B310E0(this, nCount + 1);
    Thread_140B30B90* pThread = &pData[nCount];
    pThread->Init();
    ++nCount;
    return *pThread;
}

inline void SetAffinity_140B30B90(HANDLE hThread, unsigned long long nMask)
{
    unsigned long long nProcessMask;
    unsigned long long nSystemMask;
    if (GetProcessAffinityMask(GetCurrentProcess(), &nProcessMask, &nSystemMask))
        nMask &= nProcessMask;
    SetThreadAffinityMask(hThread, nMask);
}

inline void SetPriority_140B30B90(HANDLE hThread, int nPriority)
{
    SetThreadPriority(hThread, nPriority == 0 ? GetThreadPriority(GetCurrentThread()) : g_0000000141789078[nPriority]);
}

struct ProcessorInfo_140B30B90
{
    unsigned int a00[2];
    unsigned int nProcessors;           // 0x08
};
ProcessorInfo_140B30B90* sub_0000000140BC9820();   // 0x0000000140BC9820

struct ThreadPool_140B30B90
{
    char pad_0000[0x18];
    Threads_140B30B90 tThreads;         // 0x18
};

// Starts the pool's threads (as many as there are processors when the count is 0) with an affinity mask and a priority.
// 0x0000000140B30B90
bool sub_0000000140B30B90(ThreadPool_140B30B90* pThis, unsigned int nThreads, unsigned long long nAffinity, int nPriority)
{
    if (nThreads == 0)
        nThreads = sub_0000000140BC9820()->nProcessors;
    sub_0000000140B310E0(&pThis->tThreads, nThreads);
    for (unsigned int i = 0; i < nThreads; ++i)
    {
        Thread_140B30B90& tThread = pThis->tThreads.Add();
        const SystemError_140B30B90 tError = tThread.Start(sub_0000000140B30F90, pThis);
        if (tError.nCode != 0)
        {
            char szMessage[0x100];
            ErrorText_140B30B90(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to create thread pool thread. Got error (%u): %s", tError.nCode, szMessage);
            return false;
        }
        SetAffinity_140B30B90(tThread.hThread, nAffinity);
        SetPriority_140B30B90(tThread.hThread, nPriority);
    }
    return true;
}
