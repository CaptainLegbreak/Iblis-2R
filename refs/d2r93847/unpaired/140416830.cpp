// 0x0000000140416830  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): formats into a 256-character buffer through bc's va_list formatter (0x14122A5C0).

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

int sub_000000014122A5C0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x000000014122A5C0

// 0x0000000140416830
int sub_0000000140416830(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_000000014122A5C0(szBuffer, 0x100, szFormat, args);
}
