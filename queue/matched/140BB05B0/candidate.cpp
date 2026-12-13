typedef char* va_list_140BB05B0;
extern "C" void __cdecl __va_start(va_list_140BB05B0*, ...);
#pragma intrinsic(__va_start)

void sub_0000000140BAFCF0(void* p, const char* szFormat, va_list_140BB05B0 args); // 0x0000000140BAFCF0

// 0x0000000140BB05B0
void sub_0000000140BB05B0(void* p, const char* szFormat, ...)
{
    va_list_140BB05B0 args;
    __va_start(&args, szFormat);
    sub_0000000140BAFCF0(p, szFormat, args);
    args = nullptr;   // non-original: stands in for va_end
}
