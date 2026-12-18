// Game.cpp: variadic forwarder to 0x140409510 with the va_list.

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

void* sub_0000000140409510(void* pArg, const char* szFormat, va_list args);   // 0x0000000140409510

// 0x0000000140404890
void* sub_0000000140404890(void* pArg, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140409510(pArg, szFormat, args);
}
