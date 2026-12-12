typedef char* sub_0000000140238010_Args;
extern "C" void __cdecl __va_start(sub_0000000140238010_Args* pArgs, ...);

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A48C(unsigned long long nOptions, void* pStream, const char* pFormat, void* pLocale, sub_0000000140238010_Args args);   // 0x000000014157A48C

inline int sub_0000000140238010_PrintWithLocale(void* pStream, const char* pFormat, void* pLocale, sub_0000000140238010_Args args)
{
    return sub_000000014157A48C(*static_cast<unsigned long long*>(sub_000000014005F3D0()), pStream, pFormat, pLocale, args);
}

// 0x0000000140238010
int sub_0000000140238010(void* pStream, const char* pFormat, ...)
{
    int nResult;
    sub_0000000140238010_Args args;
    __va_start(&args, pFormat);
    nResult = sub_0000000140238010_PrintWithLocale(pStream, pFormat, nullptr, args);
    args = nullptr;
    return nResult;
}
