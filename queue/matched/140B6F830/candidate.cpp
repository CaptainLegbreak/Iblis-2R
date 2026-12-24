typedef char* va_list_140B6F830;
extern "C" void __cdecl __va_start(va_list_140B6F830*, ...);
void* sub_00000001400C5D20();   // 0x00000001400C5D20
int sub_00000001414F1530(unsigned long long nOptions, void* pStream, const char* szFormat, void* pLocale, va_list_140B6F830 args);   // 0x00000001414F1530
struct Log_140B6F830 { void* p0; void* pStream; };
inline int Vfprintf_140B6F830(void* pStream, const char* szFormat, void* pLocale, va_list_140B6F830 args)
{
    return sub_00000001414F1530(*(unsigned long long*)sub_00000001400C5D20(), pStream, szFormat, pLocale, args);
}
// 0x0000000140B6F830
void sub_0000000140B6F830(Log_140B6F830* pLog, const char* szFormat, ...)
{
    va_list_140B6F830 args;
    __va_start(&args, szFormat);
    Vfprintf_140B6F830(pLog->pStream, szFormat, nullptr, args);
}
