#include "D2Assert.h"

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
void LOGMANAGER_WriteLogV(const char* szLogName, int nArg2, int nArg3, const char* szFormat, va_list args);   // 0x00000001407D0A20

// 0x00000001407D03D0
void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...)
{
    D2_ASSERT(szFormat);

    va_list args;
    __va_start(&args, szFormat);
    LOGMANAGER_WriteLogV(szLogName ? szLogName : g_00000001415F6C40, 1, 1, szFormat, args);
}
