// 0x0000000140416860  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): formats into a 128-character buffer through bc's va_list formatter (0x14122A670).

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

int sub_000000014122A670(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x000000014122A670

// 0x0000000140416860
int sub_0000000140416860(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_000000014122A670(szBuffer, 0x80, szFormat, args);
}
