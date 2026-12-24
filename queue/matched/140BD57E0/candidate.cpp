typedef char* va_list_140BD57E0;
extern "C" void __cdecl __va_start(va_list_140BD57E0*, ...);
#pragma intrinsic(__va_start)

struct String_1400357E0;
void sub_0000000140B47350(String_1400357E0* pString, const char* pFormat, void* pArgs);   // 0x0000000140B47350

// 0x0000000140BD57E0
void sub_0000000140BD57E0(void* p, const char* szFormat, ...)
{
    va_list_140BD57E0 args;
    __va_start(&args, szFormat);
    sub_0000000140B47350((String_1400357E0*)p, szFormat, (void*)args);
    args = nullptr;   // non-original: stands in for va_end
}
