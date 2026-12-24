typedef char* sub_00000001401F3360_Args;
extern "C" void __cdecl __va_start(sub_00000001401F3360_Args* pArgs, ...);

void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1530(unsigned long long nOptions, void* pStream, const char* pFormat, void* pLocale, sub_00000001401F3360_Args args);   // 0x00000001414F1530

inline int sub_00000001401F3360_PrintWithLocale(void* pStream, const char* pFormat, void* pLocale, sub_00000001401F3360_Args args)
{
    return sub_00000001414F1530(*static_cast<unsigned long long*>(sub_00000001400C5D20()), pStream, pFormat, pLocale, args);
}

// 0x00000001401F3360
int sub_00000001401F3360(void* pStream, const char* pFormat, ...)
{
    int nResult;
    sub_00000001401F3360_Args args;
    __va_start(&args, pFormat);
    nResult = sub_00000001401F3360_PrintWithLocale(pStream, pFormat, nullptr, args);
    args = nullptr;
    return nResult;
}
