typedef char* va_list_140A40480;
extern "C" void __cdecl __va_start(va_list_140A40480*, ...);
void* sub_00000001414F8118(unsigned int nIndex);   // 0x00000001414F8118
void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1530(unsigned long long nOptions, void* pStream, const char* szFormat, void* pLocale, va_list_140A40480 args);   // 0x00000001414F1530

__forceinline int Vfprintf_140A40480(void* pStream, const char* szFormat, void* pLocale, va_list_140A40480 args)
{
    return sub_00000001414F1530(*(unsigned long long*)sub_00000001400C5D20(), pStream, szFormat, pLocale, args);
}

// 0x0000000140A40480
int sub_0000000140A40480(const char* const szFormat, ...)
{
    va_list_140A40480 args;
    __va_start(&args, szFormat);
    int nResult = Vfprintf_140A40480(sub_00000001414F8118(1), szFormat, nullptr, args);
    args = nullptr;
    return nResult;
}
