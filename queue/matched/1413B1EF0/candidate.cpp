// 0x00000001413B1EF0  lane 2r-djd1
// Prints a log line to stdout: a "[tag/level] [file:line]: " prefix, the caller's formatted message, then a newline.
typedef char* sub_00000001413B1EF0_Args;
extern "C" void __cdecl __va_start(sub_00000001413B1EF0_Args* pArgs, ...);

int sub_0000000140A40480(const char* pFormat, ...);   // 0x0000000140A40480
void* sub_00000001400C5D20();   // 0x00000001400C5D20
char* sub_00000001414F8118(unsigned int x);   // 0x00000001414F8118
int sub_00000001414F1530(unsigned long long nOptions, void* pStream, const char* pFormat, void* pLocale, sub_00000001413B1EF0_Args args);   // 0x00000001414F1530

// The CRT's inline vprintf: stdout, the local printf options, no locale.
inline int sub_00000001413B1EF0_VPrint(const char* pFormat, sub_00000001413B1EF0_Args args)
{
    void* pStream = ((void*)sub_00000001414F8118(1));
    return sub_00000001414F1530(*static_cast<unsigned long long*>(sub_00000001400C5D20()), pStream, pFormat, nullptr, args);
}

// 0x00000001413B1EF0
void sub_00000001413B1EF0(const char* pTag, int nLevel, const char* pFile, int nLine, const char* pFormat, ...)
{
    sub_00000001413B1EF0_Args args;
    __va_start(&args, pFormat);
    sub_0000000140A40480("[%s/%d] [%s:%d]: ", pTag, nLevel, pFile, nLine);
    sub_00000001413B1EF0_VPrint(pFormat, args);
    sub_0000000140A40480("\n");
}
