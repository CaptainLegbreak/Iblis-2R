// Variadic debug print: forwards to ERRORMANAGER_DebugPrintV with flags 0. Written from the disassembly.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

void ERRORMANAGER_DebugPrintV(unsigned int nFlags, const char* szFormat, va_list args);   // 0x00000001409E82F0

// 0x00000001409E5850
void sub_00000001409E5850(const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    ERRORMANAGER_DebugPrintV(0, szFormat, args);
}
