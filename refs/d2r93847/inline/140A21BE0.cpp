// 0x0000000140A21BE0  Fog LogManager: LOGMANAGER_LogWritePrefixedLine
// From Iblis-Codex's LOGMANAGER_LogWritePrefixedLine (Source/Fog/Src/LogManager.cpp), as the verified sibling
// 0x140A22600 adapts LOGMANAGER_LogWritePrefixed: D2R has no assert on the format and substitutes the empty text
// for a null format too. D2RLoader redirected the call to WriteLogV to D2RCore's EnqueueFormattedMessageV.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

extern const char gszEmptyAssertText[];   // 0x0000000141CB7F00

void sub_0000000140A22600_EnqueueFormattedMessageV(const char* szPrefix, int a2, int a3, const char* szFormat, va_list args);

// 0x0000000140A21BE0
void LOGMANAGER_LogWritePrefixedLine(const char* szPrefix, const char* szFormat, ...)
{
    if (!szFormat)
    {
        szFormat = gszEmptyAssertText;
    }
    if (!szPrefix)
    {
        szPrefix = gszEmptyAssertText;
    }
    va_list args;
    va_start(args, szFormat);
    sub_0000000140A22600_EnqueueFormattedMessageV(szPrefix, 1, 1, szFormat, args);
}
