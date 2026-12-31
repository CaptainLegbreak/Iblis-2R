#include <atomic>
#include <algorithm>
#include <intrin.h>
#include <string.h>

extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause)

extern "C" const char* __cdecl FOG_GetReturnAddress();   // 0x000000014074FF70
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0); exit(-1); }

typedef unsigned __int64 uint64_t;
typedef unsigned int uint32_t;
typedef void* HANDLE;
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventW(void* pSecurity, int bManualReset, int bInitialState, const wchar_t* szName);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateThread(void* pSecurity, unsigned long long nStack, unsigned long (__stdcall* pfnStart)(void*),
    void* pArgument, unsigned long dwFlags, unsigned long* pdwThreadId);
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void* pfnFilter);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread);
extern "C" unsigned long long __cdecl _beginthreadex(void* pSecurity, unsigned int nStackSize,
    unsigned int (__stdcall* pfnStart)(void*), void* pArgList, unsigned int nInitFlag, unsigned int* pThreadId);   // 0x00000001414FBD38
extern "C" int* __cdecl _errno();   // 0x00000001414F8454
typedef void (*SignalHandler)();
SignalHandler sub_00000001414FCE9C(int nSignal, SignalHandler pfnHandler);   // 0x00000001414FCE9C
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

// The assert hook: which of the eight copies of a caller is taken is remembered by the hook's address.
typedef bool (*AssertHook)(const char* szKind, const char* szExpression, const char* szMessage, const char* szFile, int nLine, char* pContext);
bool sub_000000014074CFB0(const char* szKind, const char* szExpression, const char* szMessage, const char* szFile, int nLine, char* pContext);   // 0x000000014074CFB0
extern std::atomic<unsigned int> g_0000000141E3F528;   // 0x0000000141E3F528
extern AssertHook g_0000000141E3F530[8];   // 0x0000000141E3F530
extern void* const g_00000001415C3680[8];   // 0x00000001415C3680
extern void* g_0000000141C2D870;   // 0x0000000141C2D870

inline void* Register(AssertHook pfn)
{
    for (AssertHook* p = g_0000000141E3F530; p != g_0000000141E3F530 + 8; ++p)
    {
        AssertHook const pfnOther = *p;
        if (pfnOther == pfn)
            return g_00000001415C3680[p - g_0000000141E3F530];
        if (!pfnOther)
        {
            const unsigned int n = g_0000000141E3F528.fetch_add(1);
            if (n >= 8)
                return nullptr;
            g_0000000141E3F530[n] = pfn;
            return g_00000001415C3680[n];
        }
    }
    return nullptr;
}
inline void SetAssertHook(AssertHook pfn)
{
    void* p = Register(pfn); g_0000000141C2D870 = p ? p : g_0000000141C2D870;
}
inline void* Lookup2(AssertHook pfn);

extern _RTL_CRITICAL_SECTION g_0000000141E4F748;   // 0x0000000141E4F748
extern _RTL_CRITICAL_SECTION g_0000000141E3F708;   // 0x0000000141E3F708
extern HANDLE g_0000000141E3F6D0;   // 0x0000000141E3F6D0
extern HANDLE g_0000000141E4F780;   // 0x0000000141E4F780
extern unsigned long g_0000000141CFBF08;   // 0x0000000141CFBF08
extern bool g_0000000141E3F695;   // 0x0000000141E3F695
unsigned long __stdcall sub_0000000140B6EE40(void* pArgument);   // 0x0000000140B6EE40

// Starts the thread that writes crash dumps.
inline void CrashDumpInit()
{
    InitializeCriticalSection(&g_0000000141E4F748);
    InitializeCriticalSection(&g_0000000141E3F708);
    g_0000000141E3F6D0 = CreateEventW(nullptr, 0, 0, nullptr);
    g_0000000141E4F780 = CreateEventW(nullptr, 0, 0, nullptr);
    CreateThread(nullptr, 0x40000, sub_0000000140B6EE40, nullptr, 0x10000, &g_0000000141CFBF08);
    g_0000000141E3F695 = IsDebuggerPresent() != 1;
}

extern void* g_0000000141E51BA8;   // 0x0000000141E51BA8
extern void* g_0000000141E51B90;   // 0x0000000141E51B90
extern SignalHandler g_0000000141E51B98;   // 0x0000000141E51B98
extern void* g_0000000141E51BA0;   // 0x0000000141E51BA0
extern char g_0000000141E51790[0x400];   // 0x0000000141E51790
void sub_000000014074EAD0();   // 0x000000014074EAD0
void sub_0000000140B72080();   // 0x0000000140B72080
long __stdcall sub_0000000140B71BD0(void* pPointers);   // 0x0000000140B71BD0

inline void SetCrashHandler(void* pfnHandler, void* pContext)
{
    g_0000000141E51BA8 = pfnHandler;
    g_0000000141E51B90 = pContext;
    g_0000000141E51B98 = sub_00000001414FCE9C(22, sub_0000000140B72080);
    g_0000000141E51BA0 = SetUnhandledExceptionFilter((void*)sub_0000000140B71BD0);
}

int sub_0000000140B3B3D0(void* pThis, char* pBuffer, unsigned long long nBufferSize);   // 0x0000000140B3B3D0
unsigned long long sub_0000000140B3B480(char* szPath);   // 0x0000000140B3B480

// Cuts a path off behind its last separator; one that has none, or only the root's, is cut to the root.
__forceinline void OsPathStripFilename(char* szPath)
{
    char* pEnd = szPath;
    char* p = szPath;
    int c = *p++;
    while (c)
    {
        if (c == '/' || c == '\\')
            pEnd = p;
        c = *p++;
    }
    if (pEnd != szPath)
    {
        char* const pRoot = szPath + sub_0000000140B3B480(szPath);
        if (pEnd < pRoot)
        {
            *pRoot = 0;
            return;
        }
    }
    *pEnd = 0;
}
__forceinline void OsGetExeFolder(char* szPath, unsigned int nSize)
{
    sub_0000000140B3B3D0(nullptr, szPath, nSize);
    OsPathStripFilename(szPath);
}

// Copies what fits and returns the length of the whole source.
inline unsigned long long StrLCopy(char* szDest, const char* szSource, unsigned long long nSize)
{
    char* d = szDest;
    unsigned long long n = nSize;
    const char* s = szSource;
    if (n != 0)
    {
        while (--n != 0)
        {
            if ((*d++ = *s++) == 0)
                break;
        }
    }
    if (n == 0)
    {
        if (nSize != 0)
            *d = 0;
        while (*s++) {}
    }
    return s - szSource - 1;
}
inline void SetCrashFolder(const char* szPath)
{
    if (StrLCopy(g_0000000141E51790, szPath, 0x400) >= 0x400)
        g_0000000141E51790[0] = 0;
}

inline void SStrCopySafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength < nSize - 1 ? nSourceLength : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};
union D2LargeTimeStrc
{
    struct
    {
        uint32_t dwLow;                     // 0x00
        uint32_t dwHigh;                    // 0x04
    };
    uint64_t qwValue;                       // 0x00
};
struct D2LogDateStrc
{
    int aField[10];                         // 0x00
};
struct D2TimeZoneInfoStrc
{
    int nBias;                              // 0x00
    char unk0x04[0xAC - 0x04];
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(D2TimeZoneInfoStrc* pTimeZoneInfo);
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
D2LogDateStrc sub_0000000140B4E020(uint64_t nTime, int nBias);   // 0x0000000140B4E020
extern int gnTimeZoneBias;   // 0x0000000141C44230

inline uint64_t LOGMANAGER_GetTime()
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    D2LargeTimeStrc tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    return (tTime.qwValue - 0x19DB1DED53E8000) * 100;
}
inline int Adjust(int n, bool b) { if (b) n -= 60; return n; }
inline int Adjust2(int n, unsigned long k) { if (k == 2) n -= 60; return -n; }
inline int GetHour() { return 60; }
inline int OsBias()
{
    D2TimeZoneInfoStrc tTimeZoneInfo = {};
    const unsigned long n = GetTimeZoneInformation(&tTimeZoneInfo);
    unsigned int nBias = tTimeZoneInfo.nBias;
    // non-original: the subtraction as an intrinsic; written as an operator it comes out as an addition of -60.
    if (n == 2)
        _subborrow_u32(0, nBias, 60, &nBias);
    return -(int)nBias;
}
inline int LOGMANAGER_GetTimeZoneBias()
{
    if (gnTimeZoneBias == -1)
        gnTimeZoneBias = OsBias();
    return gnTimeZoneBias;
}

extern bool g_0000000141E0ABBC;   // 0x0000000141E0ABBC
extern int g_0000000141E0A8AC;   // 0x0000000141E0A8AC
extern void* g_0000000141E0B788;   // 0x0000000141E0B788
extern const void* volatile g_0000000141E0B790;   // 0x0000000141E0B790
extern void* g_0000000141E0B798;   // 0x0000000141E0B798
extern D2LogDateStrc g_0000000141E0B760;   // 0x0000000141E0B760
extern int g_0000000141E0CC90[20];   // 0x0000000141E0CC90
struct LogName_14074F2F0
{
    char szName[260];                       // 0x00
};
extern LogName_14074F2F0 g_0000000141E0B7F0[20];   // 0x0000000141E0B7F0
unsigned int __stdcall sub_0000000140B4CD70(void* pArg);   // 0x0000000140B4CD70
void sub_000000014075F650();   // 0x000000014075F650

inline void StartLogThread()
{
    const unsigned long long hThread = _beginthreadex(0, 0, sub_0000000140B4CD70, &g_0000000141E0B788, 4, 0);
    if (!hThread)
    {
        _errno();
        return;
    }
    g_0000000141E0B788 = (void*)hThread;
    while (g_0000000141E0B790)
        _mm_pause();
    g_0000000141E0B790 = (const void*)sub_000000014075F650;
    g_0000000141E0B798 = 0;
    ResumeThread(g_0000000141E0B788);
}
inline void LogInit()
{
    g_0000000141E0ABBC = false;
    StartLogThread();
    g_0000000141E0A8AC = 1;
    const uint64_t nTime = LOGMANAGER_GetTime();
    g_0000000141E0B760 = sub_0000000140B4E020(nTime, LOGMANAGER_GetTimeZoneBias());
    for (unsigned int i = 0; i < 20; ++i)
        g_0000000141E0CC90[i] = 1;
    for (int i = 0; i < 20; ++i)
        g_0000000141E0B7F0[i].szName[0] = 0;
}

extern int g_0000000141E0955C;   // 0x0000000141E0955C
extern int g_0000000141C1A550;   // 0x0000000141C1A550
extern int g_0000000141C1A554;   // 0x0000000141C1A554
extern const char* g_0000000141C1A558;   // 0x0000000141C1A558
extern const char* g_0000000141C1A560;   // 0x0000000141C1A560
extern const char* g_0000000141C1A568;   // 0x0000000141C1A568
extern const char* g_0000000141C1A570;   // 0x0000000141C1A570
extern const char* g_0000000141C1A578;   // 0x0000000141C1A578
extern const char* g_0000000141C1A580;   // 0x0000000141C1A580
extern const char* g_0000000141C1A5F0;   // 0x0000000141C1A5F0
extern const char* g_0000000141C1A5F8;   // 0x0000000141C1A5F8
extern char g_0000000141E09548[0x14];   // 0x0000000141E09548
extern char g_0000000141E09560[0x20];   // 0x0000000141E09560
extern _RTL_SRWLOCK g_0000000141E09D90;   // 0x0000000141E09D90
extern const unsigned int g_0000000141578EC0[32];   // 0x0000000141578EC0
extern const unsigned int g_0000000141578E10[32];   // 0x0000000141578E10
void sub_0000000140750050(char* szBuffer, const char* szFormat, ...);   // 0x0000000140750050
void sub_000000014074CBB0();   // 0x000000014074CBB0
void sub_000000014074F900();   // 0x000000014074F900
void sub_000000014074FAA0();   // 0x000000014074FAA0
void sub_000000014074EED0(const char* szText, const char* szMessage, int nArg3, int nArg4, int nLine, int nArg6, bool bArg7);   // 0x000000014074EED0
extern void* g_0000000141E3F580;   // 0x0000000141E3F580

// Sets up the error manager once: the hooks for asserts and crashes, what a crash report says of the program, the log and
// its thread.
// 0x000000014074F2F0
void sub_000000014074F2F0(const char* szProduct, const char* szVersion)
{
    if (g_0000000141E0955C)
    {
        sub_000000014074CBB0();
        return;
    }
    SetAssertHook(sub_000000014074CFB0);
    CrashDumpInit();
    SetCrashHandler((void*)sub_000000014074EAD0, nullptr);
    char szPath[272];
    OsGetExeFolder(szPath, 260);
    SetCrashFolder(szPath);
    g_0000000141C1A550 = 12;
    g_0000000141C1A554 = 0x4B01;
    g_0000000141C1A558 = "Diablo II: Resurrected";
    g_0000000141C1A560 = "Diablo II: Resurrected";
    g_0000000141C1A5F0 = "Diablo II: Resurrected";
    sub_0000000140750050(g_0000000141E09548, "D2 %d.%d.%d.%d", 1, 15, 0, 0x16713);
    g_0000000141C1A5F8 = g_0000000141E09548;
    g_0000000141C1A568 = "91923";
    g_0000000141C1A570 = "Windows";
    g_0000000141C1A578 = ".ClassicErrorReporter";
    g_0000000141C1A580 = ".ClassicErrorReporter";
    if (szVersion)
        SStrCopySafe(g_0000000141E09560, szVersion, sizeof(g_0000000141E09560));
    InitializeSRWLock(&g_0000000141E09D90);
    g_0000000141E0955C = 1;
    for (int i = 0; i < 32; ++i)
    {
        D2_ASSERT(g_0000000141578EC0[i] == 1u << i);
        D2_ASSERT(g_0000000141578E10[i] == ~(1u << i));
    }
    sub_000000014074F900();
    LogInit();
    sub_000000014074CBB0();
    atexit(sub_000000014074FAA0);
    g_0000000141E3F580 = (void*)sub_000000014074EED0;
}
