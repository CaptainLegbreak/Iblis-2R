extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();

typedef void* (*DbgProc)();
struct DbgHelpStrc
{
    void* hModule;
    int nRefs;
    DbgProc pStackWalk64;
    DbgProc pSymFunctionTableAccess64;
    DbgProc pSymGetLineFromAddrW64;
    DbgProc pSymGetModuleBase64;
    DbgProc pSymGetModuleInfoW64;
    DbgProc pSymGetOptions;
    DbgProc pSymGetSymFromAddr64;
    DbgProc pSymInitializeW;
    DbgProc pSymCleanup;
    DbgProc pSymSetOptions;
    DbgProc pSymEnumerateModulesW64;
    DbgProc pSymEnumerateSymbolsW64;
    DbgProc pMiniDumpWriteDump;
};
int sub_0000000140BD42E0_Load(DbgHelpStrc* pThis);   // 0x0000000140BD42E0
extern DbgHelpStrc g_0000000141E53930;   // 0x0000000141E53930
extern int g_0000000141DEB130;   // 0x0000000141DEB130

// The parts of windows.h and dbghelp.h that writing a dump needs.
struct EXCEPTION_RECORD_140BD7340
{
    unsigned long ExceptionCode;            // 0x00
};
struct EXCEPTION_POINTERS_140BD7340
{
    EXCEPTION_RECORD_140BD7340* ExceptionRecord;   // 0x00
    void* ContextRecord;                    // 0x08
};
#pragma pack(push, 4)
struct MINIDUMP_EXCEPTION_INFORMATION_140BD7340
{
    unsigned long ThreadId;                 // 0x00
    EXCEPTION_POINTERS_140BD7340* ExceptionPointers;   // 0x04
    int ClientPointers;                     // 0x0C
};
struct MINIDUMP_USER_STREAM_140BD7340
{
    unsigned long Type;                     // 0x00
    unsigned long BufferSize;               // 0x04
    void* Buffer;                           // 0x08
};
struct MINIDUMP_USER_STREAM_INFORMATION_140BD7340
{
    unsigned long UserStreamCount;          // 0x00
    MINIDUMP_USER_STREAM_140BD7340* UserStreamArray;   // 0x04
};
#pragma pack(pop)
typedef int (__stdcall *MiniDumpWriteDump_140BD7340)(void* hProcess, unsigned long nProcessId, void* hFile, int nDumpType,
    MINIDUMP_EXCEPTION_INFORMATION_140BD7340* pException, MINIDUMP_USER_STREAM_INFORMATION_140BD7340* pStreams, void* pCallback);

struct DumpJob_140BD7340
{
    void* hFile;                            // 0x00
    EXCEPTION_POINTERS_140BD7340* pExceptionPointers;   // 0x08
    unsigned long nThreadId;                // 0x10
    int bWritten;                           // 0x14
    unsigned int nComments;                 // 0x18
    const char** ppszComments;              // 0x20
};

// The thread that writes a crash dump: up to 16 comments go in as streams of their own, and the exception goes in unless
// it is only a failed assertion.
// 0x0000000140BD7340
unsigned long sub_0000000140BD7340(DumpJob_140BD7340* pJob)
{
    int bWritten = 0;
    if (sub_0000000140BD42E0_Load(&g_0000000141E53930))
    {
        MiniDumpWriteDump_140BD7340 pfnWriteDump = (MiniDumpWriteDump_140BD7340)g_0000000141E53930.pMiniDumpWriteDump;
        if (pfnWriteDump)
        {
            MINIDUMP_EXCEPTION_INFORMATION_140BD7340 tException;
            tException.ThreadId = pJob->nThreadId;
            tException.ExceptionPointers = pJob->pExceptionPointers;
            tException.ClientPointers = 0;
            MINIDUMP_USER_STREAM_140BD7340 aStreams[16];
            unsigned int nStreams = 0;
            for (unsigned int i = 0; i < pJob->nComments; ++i)
            {
                if (pJob->ppszComments[i] && nStreams < 16)
                {
                    aStreams[nStreams].Type = 0x1000 + nStreams;
                    aStreams[nStreams].BufferSize = (unsigned long)strlen(pJob->ppszComments[i]) + 1;
                    aStreams[nStreams].Buffer = (void*)pJob->ppszComments[i];
                    ++nStreams;
                }
            }
            MINIDUMP_USER_STREAM_INFORMATION_140BD7340 tStreams;
            tStreams.UserStreamCount = nStreams;
            tStreams.UserStreamArray = aStreams;
            const bool bException = pJob->pExceptionPointers && pJob->pExceptionPointers->ExceptionRecord
                && pJob->pExceptionPointers->ExceptionRecord->ExceptionCode != 0xC0000420;
            const int nDumpType = g_0000000141DEB130 ? 2 : 0x40;
            void* const hFile = pJob->hFile;
            const unsigned long nProcessId = GetCurrentProcessId();
            void* const hProcess = GetCurrentProcess();
            bWritten = pfnWriteDump(hProcess, nProcessId, hFile, nDumpType, bException ? &tException : nullptr, &tStreams, nullptr);
        }
        --g_0000000141E53930.nRefs;
    }
    pJob->bWritten = bWritten;
    return 0;
}
