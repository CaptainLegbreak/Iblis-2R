typedef char* va_list_1402C2420;
extern "C" void __cdecl __va_start(va_list_1402C2420*, ...);
#pragma intrinsic(__va_start)

// 0x00000001402C2420
void sub_00000001402C2420(void* pA, const char* szFormat, ...)
{
    va_list_1402C2420 args;
    __va_start(&args, szFormat);
    args = nullptr;   // non-original: stands in for va_end
}
