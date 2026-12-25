// Formats a message into a heap buffer and sends it to the debugger, keeping the socket error code unchanged.
typedef char* Args_1413229F0;
extern "C" void __cdecl __va_start(Args_1413229F0* pArgs, ...);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
extern "C" __declspec(dllimport) void __stdcall WSASetLastError(int iError);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1794(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, Args_1413229F0 args);   // 0x00000001414F1794
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them
void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the CRT malloc, called here with the size; its own body is a tail call that forwards it
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the CRT free, called here with the block; other units declared it from a tail call
// 0x00000001413229F0
void sub_00000001413229F0(void* pUnused, const char* pFormat, ...)
{
    int nError = WSAGetLastError();
    Args_1413229F0 args;
    __va_start(&args, pFormat);
    unsigned long long* pOptions = static_cast<unsigned long long*>(sub_00000001400C5D20());
    int nLength = sub_00000001414F1794(*pOptions | 2, nullptr, 0, pFormat, nullptr, args);
    nLength = nLength < 0 ? -1 : nLength;
    char* pBuffer = static_cast<char*>(sub_00000001414F7728(nLength + 1));
    if (pBuffer)
    {
        sub_00000001414F1794(*pOptions | 1, pBuffer, (unsigned long long)-1, pFormat, nullptr, args);
        OutputDebugStringA(pBuffer);
        sub_00000001414E8158(pBuffer);
    }
    WSASetLastError(nError);
}
