typedef char* sub_00000001414AEEB0_Args;
extern "C" void __cdecl __va_start(sub_00000001414AEEB0_Args* pArgs, ...);

void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F15BC(unsigned long long nOptions, void* pStream, const char* pFormat, void* pLocale, sub_00000001414AEEB0_Args args);   // 0x00000001414F15BC

inline int sub_00000001414AEEB0_PrintWithLocale(void* pStream, const char* pFormat, void* pLocale, sub_00000001414AEEB0_Args args)
{
    return sub_00000001414F15BC(*static_cast<unsigned long long*>(sub_00000001400C5D20()), pStream, pFormat, pLocale, args);
}

// 0x00000001414AEEB0
int sub_00000001414AEEB0(void* pStream, const char* pFormat, ...)
{
    int nResult;
    sub_00000001414AEEB0_Args args;
    __va_start(&args, pFormat);
    nResult = sub_00000001414AEEB0_PrintWithLocale(pStream, pFormat, nullptr, args);
    args = nullptr;
    return nResult;
}
