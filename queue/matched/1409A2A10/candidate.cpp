typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#pragma intrinsic(__va_start)

void* sub_00000001409A28E0(void* p1, bool p2, void* p3, void* p4, int n5, void* p6, va_list args);   // 0x00000001409A28E0
// iblis: differs the second argument is a bool (movzx edx, r11b at the call)

struct sub_00000001409A2A10Result
{
    void* pValue;
};

struct sub_00000001409A2A10Strc
{
    void* pUnk0;
    void* pTarget;
    sub_00000001409A2A10Result sub_00000001409A2A10(bool bFlag, void* pArg, void* pValue, void* pFormat, ...);
};

// 0x00000001409A2A10
sub_00000001409A2A10Result sub_00000001409A2A10Strc::sub_00000001409A2A10(bool bFlag, void* pArg, void* pValue, void* pFormat, ...)
{
    va_list args;
    __va_start(&args, pFormat);
    sub_00000001409A28E0(pTarget, bFlag, pArg, pValue, 0, pFormat, args);
    sub_00000001409A2A10Result result;
    result.pValue = pValue;
    return result;
}
