typedef char* va_list;
#define va_start(ap, v) ((void)(__va_start(&ap, v)))
#define va_end(ap) ((void)(ap = (va_list)0))
extern "C" void __cdecl __va_start(va_list*, ...);

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* pOutputString);
int sub_0000000140776E40(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pUnused, va_list args);   // 0x0000000140776E40

// Formats the message into a 0x800-byte buffer (truncated, always terminated) and writes it to the debugger.
// 0x00000001408CB4D0
void sub_00000001408CB4D0(const char* pFormat, ...)
{
    char szBuffer[0x800];
    va_list args;
    va_start(args, pFormat);
    sub_0000000140776E40(szBuffer, sizeof(szBuffer), (unsigned long long)-1, pFormat, nullptr, args);
    szBuffer[sizeof(szBuffer) - 1] = '\0';
    OutputDebugStringA(szBuffer);
}
