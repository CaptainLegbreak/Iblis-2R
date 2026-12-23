typedef char* sub_000000014153D4F0_Args;
extern "C" void __cdecl __va_start(sub_000000014153D4F0_Args* pArgs, ...);

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A518(unsigned long long nOptions, void* pStream, const char* pFormat, void* pLocale, sub_000000014153D4F0_Args args);   // 0x000000014157A518

inline int sub_000000014153D4F0_PrintWithLocale(void* pStream, const char* pFormat, void* pLocale, sub_000000014153D4F0_Args args)
{
    return sub_000000014157A518(*static_cast<unsigned long long*>(sub_000000014005F3D0()), pStream, pFormat, pLocale, args);
}

// 0x000000014153D4F0
int sub_000000014153D4F0(void* pStream, const char* pFormat, ...)
{
    int nResult;
    sub_000000014153D4F0_Args args;
    __va_start(&args, pFormat);
    nResult = sub_000000014153D4F0_PrintWithLocale(pStream, pFormat, nullptr, args);
    args = nullptr;
    return nResult;
}
