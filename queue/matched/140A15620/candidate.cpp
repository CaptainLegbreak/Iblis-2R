typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)

void* sub_0000000140A154F0(void* p1, bool p2, void* p3, void* p4, int n5, void* p6, va_list args);   // 0x0000000140A154F0
// iblis: differs the second argument is a bool (movzx edx, r11b at the call)

struct sub_0000000140A15620Result
{
    void* pValue;
};

struct sub_0000000140A15620Strc
{
    void* pUnk0;
    void* pTarget;
    sub_0000000140A15620Result sub_0000000140A15620(bool bFlag, void* pArg, void* pValue, void* pFormat, ...);
};

// 0x0000000140A15620
sub_0000000140A15620Result sub_0000000140A15620Strc::sub_0000000140A15620(bool bFlag, void* pArg, void* pValue, void* pFormat, ...)
{
    va_list args;
    __va_start(&args, pFormat);
    sub_0000000140A154F0(pTarget, bFlag, pArg, pValue, 0, pFormat, args);
    sub_0000000140A15620Result result;
    result.pValue = pValue;
    return result;
}
