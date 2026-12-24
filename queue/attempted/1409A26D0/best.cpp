// Formats a "prism:" log line into a 1 KB buffer (0x1409A2790), sends it to the debugger when one is attached and
// flag 1 is clear, otherwise to stdout, then breaks into the debugger when flag 2 asks for it.
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
struct _iobuf;
extern "C" int __cdecl fputs(const char* szText, _iobuf* pStream);
extern "C" int __cdecl fflush(_iobuf* pStream);

union Result_1409A2790
{
    unsigned long long nValue;
    struct
    {
        unsigned char nCategory;        // 0x00
        char pad01[3];
        unsigned int nCode;             // 0x04
    };
};
void sub_00000001409A2790(void* pFirst, void* pSecond, unsigned char nSeverity, const char* szContext,
                          Result_1409A2790 tResult, int nUnused, const char* szMessage);   // 0x00000001409A2790
void sub_0000000140B53460(const char* szText);   // 0x0000000140B53460
char* sub_00000001414F8118(unsigned int x);   // 0x00000001414F8118

struct LogFlags_1409A26D0
{
    bool bNoDebugger : 1;
    bool bBreak : 1;
};

// 0x00000001409A26D0
void sub_00000001409A26D0(void* pUnused, unsigned char nSeverity, const char* szContext, Result_1409A2790 tResult,
                          LogFlags_1409A26D0 tFlags, const char* szMessage)
{
    char szLine[0x400];
    sub_00000001409A2790(szLine, (void*)0x400, nSeverity, szContext, tResult, 0, szMessage);
    if (IsDebuggerPresent() && !tFlags.bNoDebugger)
        sub_0000000140B53460(szLine);
    else
    {
        fputs(szLine, (_iobuf*)sub_00000001414F8118(1));
        fflush((_iobuf*)sub_00000001414F8118(1));
    }
    if (IsDebuggerPresent() && tFlags.bBreak)
        __debugbreak();
}
