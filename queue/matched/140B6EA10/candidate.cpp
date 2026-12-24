// Iblis-Codex's ERRORMANAGER_SetMiniDumpThreadName (0x00401A70, Source/Fog/Unknown_004025F0.cpp), with the thread id
// and name its only caller passes folded in: LTCG made this copy for LOGMANAGER_DbgHelpThreadProc.

extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long dwExceptionCode, unsigned long dwExceptionFlags,
                                                                unsigned long nNumberOfArguments, const unsigned long long* pArguments);

struct D2ThreadNameInfoStrc
{
    unsigned long dwType;               // 0x00
    const char* szName;                 // 0x08
    unsigned long dwThreadID;           // 0x10
    unsigned long dwFlags;              // 0x14
};

// 0x0000000140B6EA10
void ERRORMANAGER_SetMiniDumpThreadName()
{
    if (IsDebuggerPresent() == 1)
    {
        D2ThreadNameInfoStrc tInfo;
        tInfo.dwType = 0x1000;
        tInfo.szName = "MiniDump Thread";
        tInfo.dwThreadID = (unsigned long)-1;
        tInfo.dwFlags = 0;
        __try
        {
            RaiseException(0x406D1388, 0, sizeof(tInfo) / sizeof(unsigned long), (const unsigned long long*)&tInfo);
        }
        __except (-1)
        {
        }
    }
}
