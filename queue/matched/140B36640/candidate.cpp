typedef char* va_list_140B36640;
extern "C" void __cdecl __va_start(va_list_140B36640*, ...);
#pragma intrinsic(__va_start)

void sub_0000000140B35D80(void* p, const char* szFormat, va_list_140B36640 args); // 0x0000000140B35D80

// 0x0000000140B36640
void sub_0000000140B36640(void* p, const char* szFormat, ...)
{
    va_list_140B36640 args;
    __va_start(&args, szFormat);
    sub_0000000140B35D80(p, szFormat, args);
    args = nullptr;   // non-original: stands in for va_end
}
