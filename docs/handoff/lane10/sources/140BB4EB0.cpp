struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* pText);

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern _RTL_SRWLOCK_STUB g_0000000141E538B0;   // 0x0000000141E538B0
extern char g_0000000141F26660[0x8000];   // 0x0000000141F26660
typedef char* va_list;
int sub_0000000140BD2030(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list pArgs);   // 0x0000000140BD2030

// Where converted text goes: the next free place and the end.
struct Output_140BB4EB0
{
    wchar_t* pNext;                         // 0x00
    wchar_t* pEnd;                          // 0x08
};
int sub_0000000140BB5140(const char** ppText, Output_140BB4EB0* pOutput, int* pState);   // 0x0000000140BB5140

struct Guard_140BB4EB0
{
    _RTL_SRWLOCK_STUB& tLock;
    Guard_140BB4EB0(_RTL_SRWLOCK_STUB& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140BB4EB0() { ReleaseSRWLockExclusive(&tLock); }
};

// Formats the message and hands it to the debugger, converted to wide characters a buffer at a time.
// 0x0000000140BB4EB0
void sub_0000000140BB4EB0(const char* szFormat, va_list pArgs)
{
    Guard_140BB4EB0 tGuard(g_0000000141E538B0);
    sub_0000000140BD2030(g_0000000141F26660, sizeof(g_0000000141F26660), szFormat, pArgs);
    int nState = 0;
    unsigned long long nOffset = 0;
    int nResult;
    do
    {
        wchar_t aWide[4096];
        const char* pStart = g_0000000141F26660 + nOffset;
        const char* pText = pStart;
        Output_140BB4EB0 tOutput = { aWide, aWide + 4095 };
        nResult = sub_0000000140BB5140(&pText, &tOutput, &nState);
        nOffset += pText - pStart;
        *(aWide + (tOutput.pNext - aWide)) = 0;
        OutputDebugStringW(aWide);
    }
    while (nResult == 2);
}
