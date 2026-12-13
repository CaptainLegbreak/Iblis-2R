// Formats a log message into the thread's buffer and hands it to the installed log sink.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

int sub_0000000140BD2030(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, char* pArgs);   // 0x0000000140BD2030
typedef void (*LogSink_140BD1C10)(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szMessage);
extern LogSink_140BD1C10 sub_0000000141D1CA58;   // 0x0000000141D1CA58

extern "C" unsigned long _tls_index;   // 0x00000001435B44C8
__declspec(thread) char g_szLogBuffer_140BD1C10[0x1000];

// 0x0000000140BD1C10
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...)
{
    va_list pArgs;
    va_start(pArgs, szFormat);
    char* szBuffer = g_szLogBuffer_140BD1C10;
    sub_0000000140BD2030(szBuffer, 0x1000, szFormat, pArgs);
    sub_0000000141D1CA58(szChannel, nLevel, szFile, nLine, szBuffer);
}
