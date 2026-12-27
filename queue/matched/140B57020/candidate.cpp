// iblis: tls:exe
// Formats a log message into the thread's 0x1000-byte buffer and hands it to the installed log sink.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

int sub_0000000140B57380(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, char* pArgs);   // 0x0000000140B57380
// iblis: differs the same objects under the type names this unit uses
typedef void (*LogSink_140B57020)(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szMessage);
extern LogSink_140B57020 sub_0000000141C2D880;   // 0x0000000141C2D880

// The log buffer of each thread, at 0x1F0 of the module's thread-local block.
__declspec(thread) char t_aLogBuffer[0x1000];

// 0x0000000140B57020
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...)
{
    va_list pArgs = (va_list)&szFormat + sizeof(szFormat);
    char* szBuffer = t_aLogBuffer;
    sub_0000000140B57380(szBuffer, 0x1000, szFormat, pArgs);
    sub_0000000141C2D880(szChannel, nLevel, szFile, nLine, szBuffer);
}
