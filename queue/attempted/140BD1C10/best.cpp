// Formats a log message into the thread's 0x1000-byte buffer and hands it to the installed log sink.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" unsigned long long __readgsqword(unsigned long Offset);
#pragma intrinsic(__readgsqword)

int sub_0000000140BD2030(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, char* pArgs);   // 0x0000000140BD2030
typedef void (*LogSink_140BD1C10)(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szMessage);
extern LogSink_140BD1C10 sub_0000000141D1CA58;   // 0x0000000141D1CA58

// The log buffer is a thread-local at offset 0x1F0 of the module's TLS block. The retail exe reads the TLS array
// (TEB+0x58) slot 0 directly, without loading _tls_index (an executable's index is always 0); a __declspec(thread)
// definition compiles to the _tls_index load and a SECREL relocation instead, so the block is reached by hand here.
inline char* LogBuffer_140BD1C10()
{
    char** ppTlsArray = (char**)__readgsqword(0x58);
    return ppTlsArray[0] + 0x1F0;
}

// 0x0000000140BD1C10
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...)
{
    va_list pArgs = (va_list)&szFormat + sizeof(szFormat);
    char* szBuffer = LogBuffer_140BD1C10();
    sub_0000000140BD2030(szBuffer, 0x1000, szFormat, pArgs);
    sub_0000000141D1CA58(szChannel, nLevel, szFile, nLine, szBuffer);
}
