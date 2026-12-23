// 0x0000000141440D80  lane 2r-djd1
// Prints a log line to stdout: a "[tag/level] [file:line]: " prefix, the caller's formatted message, then a newline.
typedef char* sub_0000000141440D80_Args;
extern "C" void __cdecl __va_start(sub_0000000141440D80_Args* pArgs, ...);

int sub_0000000140ABA270(const char* pFormat, ...);   // 0x0000000140ABA270
void* sub_000000014005F3D0();   // 0x000000014005F3D0
char* sub_0000000141586838(unsigned int x);   // 0x0000000141586838
int sub_000000014157A48C(unsigned long long nOptions, void* pStream, const char* pFormat, void* pLocale, sub_0000000141440D80_Args args);   // 0x000000014157A48C
extern const char g_0000000141718A84[];   // 0x0000000141718A84

// The CRT's inline vprintf: stdout, the local printf options, no locale.
inline int sub_0000000141440D80_VPrint(const char* pFormat, sub_0000000141440D80_Args args)
{
    void* pStream = ((void*)sub_0000000141586838(1));
    return sub_000000014157A48C(*static_cast<unsigned long long*>(sub_000000014005F3D0()), pStream, pFormat, nullptr, args);
}

// 0x0000000141440D80
void sub_0000000141440D80(const char* pTag, int nLevel, const char* pFile, int nLine, const char* pFormat, ...)
{
    sub_0000000141440D80_Args args;
    __va_start(&args, pFormat);
    sub_0000000140ABA270("[%s/%d] [%s:%d]: ", pTag, nLevel, pFile, nLine);
    sub_0000000141440D80_VPrint(pFormat, args);
    sub_0000000140ABA270(g_0000000141718A84);
}
