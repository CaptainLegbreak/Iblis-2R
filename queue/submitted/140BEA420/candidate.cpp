typedef char* va_list_140BEA420;
extern "C" void __cdecl __va_start(va_list_140BEA420*, ...);
void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A48C(unsigned long long nOptions, void* pStream, const char* szFormat, void* pLocale, va_list_140BEA420 args);   // 0x000000014157A48C
struct Log_140BEA420 { void* p0; void* pStream; };
inline int Vfprintf_140BEA420(void* pStream, const char* szFormat, void* pLocale, va_list_140BEA420 args)
{
    return sub_000000014157A48C(*(unsigned long long*)sub_000000014005F3D0(), pStream, szFormat, pLocale, args);
}
// 0x0000000140BEA420
void sub_0000000140BEA420(Log_140BEA420* pLog, const char* szFormat, ...)
{
    va_list_140BEA420 args;
    __va_start(&args, szFormat);
    Vfprintf_140BEA420(pLog->pStream, szFormat, nullptr, args);
}
