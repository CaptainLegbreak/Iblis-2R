// 0x00000001403591E0  D2Common\src\Levels\DesecratedZones.cpp
// D2R-only (Terror Zones; "desecrated" is the code's name for terrorized). The file's log function: writes to the
// "Desecrate" channel at level 4. The first argument is not used.
// what <stdarg.h> gives (the build has no system headers): the compiler's own va_start
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

void sub_000000014123B050_LogV(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, va_list args);   // 0x000000014123B050

// 0x00000001403591E0
void sub_00000001403591E0_Log(void*, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
#line 374 "D2Common\\src\\Levels\\DesecratedZones.cpp"
    sub_000000014123B050_LogV("Desecrate", 4, __FILE__, __LINE__, szFormat, args);
}
