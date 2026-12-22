// Formats a "prism:" log line into a 1 KB buffer (0x140A153A0), sends it to the debugger when one is attached and
// flag 1 is clear, otherwise to stdout, then breaks into the debugger when flag 2 asks for it.
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
struct _iobuf;
extern "C" int __cdecl fputs(const char* szText, _iobuf* pStream);
extern "C" int __cdecl fflush(_iobuf* pStream);

union Result_140A153A0
{
    unsigned long long nValue;
    struct
    {
        unsigned char nCategory;        // 0x00
        char pad01[3];
        unsigned int nCode;             // 0x04
    };
};
void sub_0000000140A153A0(void* pFirst, void* pSecond, unsigned char nSeverity, const char* szContext,
                          Result_140A153A0 tResult, int nUnused, const char* szMessage);   // 0x0000000140A153A0
void sub_0000000140BCE050(const char* szText);   // 0x0000000140BCE050
char* sub_0000000141586838(unsigned int x);   // 0x0000000141586838

struct LogFlags_140A152E0
{
    bool bNoDebugger : 1;
    bool bBreak : 1;
};

// 0x0000000140A152E0
void sub_0000000140A152E0(void* pUnused, unsigned char nSeverity, const char* szContext, Result_140A153A0 tResult,
                          LogFlags_140A152E0 tFlags, const char* szMessage)
{
    char szLine[0x400];
    sub_0000000140A153A0(szLine, (void*)0x400, nSeverity, szContext, tResult, 0, szMessage);
    if (IsDebuggerPresent() && !tFlags.bNoDebugger)
        sub_0000000140BCE050(szLine);
    else
    {
        fputs(szLine, (_iobuf*)sub_0000000141586838(1));
        fflush((_iobuf*)sub_0000000141586838(1));
    }
    if (IsDebuggerPresent() && tFlags.bBreak)
        __debugbreak();
}
