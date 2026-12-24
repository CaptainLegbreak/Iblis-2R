// ERRORMANAGER_DumpRegisters (Fog, D2R). Captures the context of a thread (its own with RtlCaptureContext, another one
// suspended with GetThreadContext) and writes the registers in groups, one buffer per group, to the caller's callback.
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned __int64 DWORD64;
typedef void* HANDLE;
typedef int BOOL;
typedef unsigned __int64 size_t;

union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    __int8 m128i_i8[16];
    __int16 m128i_i16[8];
    __int32 m128i_i32[4];
    __int64 m128i_i64[2];
    unsigned __int8 m128i_u8[16];
    unsigned __int16 m128i_u16[8];
    unsigned __int32 m128i_u32[4];
    unsigned __int64 m128i_u64[2];
};

struct __declspec(align(16)) M128A
{
    unsigned __int64 Low;                   // 0x00
    __int64 High;                           // 0x08
};

struct __declspec(align(16)) CONTEXT
{
    DWORD64 P1Home;                         // 0x000
    DWORD64 P2Home;                         // 0x008
    DWORD64 P3Home;                         // 0x010
    DWORD64 P4Home;                         // 0x018
    DWORD64 P5Home;                         // 0x020
    DWORD64 P6Home;                         // 0x028
    DWORD ContextFlags;                     // 0x030
    DWORD MxCsr;                            // 0x034
    WORD SegCs;                             // 0x038
    WORD SegDs;                             // 0x03A
    WORD SegEs;                             // 0x03C
    WORD SegFs;                             // 0x03E
    WORD SegGs;                             // 0x040
    WORD SegSs;                             // 0x042
    DWORD EFlags;                           // 0x044
    DWORD64 Dr0;                            // 0x048
    DWORD64 Dr1;                            // 0x050
    DWORD64 Dr2;                            // 0x058
    DWORD64 Dr3;                            // 0x060
    DWORD64 Dr6;                            // 0x068
    DWORD64 Dr7;                            // 0x070
    DWORD64 Rax;                            // 0x078
    DWORD64 Rcx;                            // 0x080
    DWORD64 Rdx;                            // 0x088
    DWORD64 Rbx;                            // 0x090
    DWORD64 Rsp;                            // 0x098
    DWORD64 Rbp;                            // 0x0A0
    DWORD64 Rsi;                            // 0x0A8
    DWORD64 Rdi;                            // 0x0B0
    DWORD64 R8;                             // 0x0B8
    DWORD64 R9;                             // 0x0C0
    DWORD64 R10;                            // 0x0C8
    DWORD64 R11;                            // 0x0D0
    DWORD64 R12;                            // 0x0D8
    DWORD64 R13;                            // 0x0E0
    DWORD64 R14;                            // 0x0E8
    DWORD64 R15;                            // 0x0F0
    DWORD64 Rip;                            // 0x0F8
    WORD ControlWord;                       // 0x100 (FltSave)
    WORD StatusWord;                        // 0x102
    unsigned char TagWord;                  // 0x104
    unsigned char Reserved1;                // 0x105
    WORD ErrorOpcode;                       // 0x106
    DWORD ErrorOffset;                      // 0x108
    WORD ErrorSelector;                     // 0x10C
    WORD Reserved2;                         // 0x10E
    DWORD DataOffset;                       // 0x110
    WORD DataSelector;                      // 0x114
    WORD Reserved3;                         // 0x116
    DWORD FltMxCsr;                         // 0x118
    DWORD FltMxCsr_Mask;                    // 0x11C
    M128A FloatRegisters[8];                // 0x120
    M128A Xmm[16];                          // 0x1A0
    unsigned char Reserved4[96];            // 0x2A0
    M128A VectorRegister[26];               // 0x300
    DWORD64 VectorControl;                  // 0x4A0
    DWORD64 DebugControl;                   // 0x4A8
    DWORD64 LastBranchToRip;                // 0x4B0
    DWORD64 LastBranchFromRip;              // 0x4B8
    DWORD64 LastExceptionToRip;             // 0x4C0
    DWORD64 LastExceptionFromRip;           // 0x4C8
};

#define CONTEXT_AMD64           0x00100000
#define CONTEXT_CONTROL         (CONTEXT_AMD64 | 0x1)
#define CONTEXT_INTEGER         (CONTEXT_AMD64 | 0x2)
#define CONTEXT_SEGMENTS        (CONTEXT_AMD64 | 0x4)
#define CONTEXT_FLOATING_POINT  (CONTEXT_AMD64 | 0x8)
#define CONTEXT_FULL            (CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_SEGMENTS | CONTEXT_FLOATING_POINT | 0x10)

#define THREAD_SUSPEND_RESUME           0x0002
#define THREAD_GET_CONTEXT              0x0008
#define THREAD_QUERY_INFORMATION        0x0040

extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall RtlCaptureContext(CONTEXT* pContext);
extern "C" __declspec(dllimport) HANDLE __stdcall OpenThread(DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwThreadId);
extern "C" __declspec(dllimport) DWORD __stdcall SuspendThread(HANDLE hThread);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);
extern "C" __declspec(dllimport) BOOL __stdcall GetThreadContext(HANDLE hThread, CONTEXT* pContext);
extern "C" __declspec(dllimport) DWORD __stdcall ResumeThread(HANDLE hThread);

int sub_0000000140B6FAE0(char* szBuffer, size_t nBufferSize, size_t nMaxCount, const char* szFormat, ...);   // 0x0000000140B6FAE0

typedef void(__fastcall* ERRORMANAGER_LineCallback)(void* pContext, const char* szText);

#define REG_LINE(n, name, value) n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "%6s:0x%016llx", name, value)
#define SEG_LINE(n, name, value) n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "%6s:0x%08x", name, value)

// 0x0000000140B70420
void ERRORMANAGER_DumpRegisters(DWORD dwThreadId, ERRORMANAGER_LineCallback pfnCallback, void* pContext)
{
    CONTEXT tContext;
    tContext.ContextFlags = CONTEXT_FULL;

    if (GetCurrentThreadId() == dwThreadId)
    {
        RtlCaptureContext(&tContext);
    }
    else
    {
        HANDLE hThread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, 0, dwThreadId);
        if (!hThread)
        {
            return;
        }

        if (SuspendThread(hThread) == (DWORD)-1)
        {
            CloseHandle(hThread);
            return;
        }

        const BOOL bResult = GetThreadContext(hThread, &tContext);
        ResumeThread(hThread);
        CloseHandle(hThread);
        if (!bResult)
        {
            return;
        }
    }

    char szName[8];
    char szBuffer[1024];

    if ((tContext.ContextFlags & CONTEXT_INTEGER) == CONTEXT_INTEGER)
    {
        size_t n = 0;
        REG_LINE(n, "RAX", tContext.Rax);
        REG_LINE(n, "RBX", tContext.Rbx);
        REG_LINE(n, "RCX", tContext.Rcx);
        REG_LINE(n, "RDX", tContext.Rdx);
        n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
        REG_LINE(n, "RBP", tContext.Rbp);
        REG_LINE(n, "RSI", tContext.Rsi);
        REG_LINE(n, "RDI", tContext.Rdi);
        REG_LINE(n, "R8", tContext.R8);
        n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
        REG_LINE(n, "R9", tContext.R9);
        REG_LINE(n, "R10", tContext.R10);
        REG_LINE(n, "R11", tContext.R11);
        REG_LINE(n, "R12", tContext.R12);
        n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
        REG_LINE(n, "R13", tContext.R13);
        REG_LINE(n, "R14", tContext.R14);
        REG_LINE(n, "R15", tContext.R15);
        sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
        pfnCallback(pContext, szBuffer);
    }

    if ((tContext.ContextFlags & CONTEXT_CONTROL) == CONTEXT_CONTROL)
    {
        size_t n = 0;
        REG_LINE(n, "RSP", tContext.Rsp);
        REG_LINE(n, "RIP", tContext.Rip);
        n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "%6s:0x%08lx", "FLG", tContext.EFlags);
        n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
        SEG_LINE(n, "CS", tContext.SegCs);
        SEG_LINE(n, "SS", tContext.SegSs);
        sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n\n");
        pfnCallback(pContext, szBuffer);
    }

    if ((tContext.ContextFlags & CONTEXT_SEGMENTS) == CONTEXT_SEGMENTS)
    {
        size_t n = 0;
        SEG_LINE(n, "DS", tContext.SegDs);
        SEG_LINE(n, "ES", tContext.SegEs);
        SEG_LINE(n, "FS", tContext.SegFs);
        SEG_LINE(n, "GS", tContext.SegGs);
        sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n\n");
        pfnCallback(pContext, szBuffer);
    }

    if ((tContext.ContextFlags & CONTEXT_FLOATING_POINT) == CONTEXT_FLOATING_POINT)
    {
        unsigned int i = 0;
        do
        {
            unsigned int j = 0;
            size_t n = 0;
            for (; j < 2 && i < 16; ++j, ++i)
            {
                const M128A tXmm = tContext.Xmm[i];
                sub_0000000140B6FAE0(szName, sizeof(szName), (size_t)-1, "XMM%u", i);
                const DWORD* pParts = (const DWORD*)&tXmm;
                n += sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "%6s:0x%08lx 0x%08lx 0x%08lx 0x%08lx", szName, pParts[0], pParts[1], pParts[2], pParts[3]);
            }
            sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
            pfnCallback(pContext, szBuffer);
        }
        while (i < 16);

        const size_t n = sub_0000000140B6FAE0(szBuffer, sizeof(szBuffer), (size_t)-1, "%6s:0x%08lx", "MXCSR", tContext.FltMxCsr);
        sub_0000000140B6FAE0(szBuffer + n, sizeof(szBuffer) - n, (size_t)-1, "\n");
        pfnCallback(pContext, szBuffer);
    }
}
