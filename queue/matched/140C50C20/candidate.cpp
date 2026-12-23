typedef char* va_list_140C50C20;
extern "C" void __cdecl __va_start(va_list_140C50C20*, ...);
#pragma intrinsic(__va_start)

struct String_140035890;
void sub_0000000140BC1690(String_140035890* pString, const char* pFormat, void* pArgs);   // 0x0000000140BC1690

// 0x0000000140C50C20
void sub_0000000140C50C20(void* p, const char* szFormat, ...)
{
    va_list_140C50C20 args;
    __va_start(&args, szFormat);
    sub_0000000140BC1690((String_140035890*)p, szFormat, (void*)args);
    args = nullptr;   // non-original: stands in for va_end
}
