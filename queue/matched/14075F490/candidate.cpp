#include "D2Assert.h"

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
void LOGMANAGER_WriteLogV(const char* szLogName, int nArg2, int nArg3, const char* szFormat, va_list args);   // 0x000000014075FAE0

// 0x000000014075F490
void sub_000000014075F490(const char* szLogName, const char* szFormat, ...)
{
    D2_ASSERT(szFormat);

    va_list args;
    __va_start(&args, szFormat);
    LOGMANAGER_WriteLogV(szLogName ? szLogName : "", 1, 1, szFormat, args);
}
