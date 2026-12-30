struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* pText);

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern _RTL_SRWLOCK_STUB g_0000000141D64508;   // 0x0000000141D64508
extern char g_0000000141E373F0[0x8000];   // 0x0000000141E373F0
typedef char* va_list;
long long sub_0000000140B57380(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list pArgs);   // 0x0000000140B57380

// Where converted text goes: the next free place and the end.
struct Output_140B3AF40
{
    wchar_t* pNext;                         // 0x00
    wchar_t* pEnd;                          // 0x08
};
int sub_0000000140B3B1D0(const char** ppText, Output_140B3AF40* pOutput, int* pState);   // 0x0000000140B3B1D0

// Converts as much of the text as fits; tells how much was read and written where the caller wants to know.
inline int Convert_140B3AF40(const char* pText, wchar_t* pOut, unsigned long long nOut, int& nState, unsigned long long* pnRead, unsigned long long* pnWritten)
{
    const char* pNext = pText;
    Output_140B3AF40 tOutput = { pOut, pOut + nOut };
    const int nResult = sub_0000000140B3B1D0(&pNext, &tOutput, &nState);
    if (pnRead)
        *pnRead = pNext - pText;
    if (pnWritten)
        *pnWritten = tOutput.pNext - pOut;
    return nResult;
}

struct Guard_140B3AF40
{
    _RTL_SRWLOCK_STUB& tLock;
    Guard_140B3AF40(_RTL_SRWLOCK_STUB& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140B3AF40() { ReleaseSRWLockExclusive(&tLock); }
};

// Formats the message and hands it to the debugger, converted to wide characters a buffer at a time.
// 0x0000000140B3AF40
void sub_0000000140B3AF40(const char* szFormat, va_list pArgs)
{
    Guard_140B3AF40 tGuard(g_0000000141D64508);
    sub_0000000140B57380(g_0000000141E373F0, sizeof(g_0000000141E373F0), szFormat, pArgs);
    int nState = 0;
    unsigned long long nOffset = 0;
    int nResult;
    do
    {
        wchar_t aWide[4096];
        unsigned long long nRead, nWritten;
        nResult = Convert_140B3AF40(g_0000000141E373F0 + nOffset, aWide, 4095, nState, &nRead, &nWritten);
        nOffset += nRead;
        *(aWide + nWritten) = 0;
        OutputDebugStringW(aWide);
    }
    while (nResult == 2);
}
