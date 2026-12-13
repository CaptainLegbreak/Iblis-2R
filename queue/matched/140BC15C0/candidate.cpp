typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

struct sub_0000000140BC15C0_String;
void sub_0000000140BC1720(sub_0000000140BC15C0_String* pString, const wchar_t* szFormat, va_list pArgs);   // 0x0000000140BC1720

struct sub_0000000140BC15C0_String
{
    wchar_t* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    wchar_t szBuffer[8];

    sub_0000000140BC15C0_String(const wchar_t* szFormat, ...);
};

// 0x0000000140BC15C0
sub_0000000140BC15C0_String::sub_0000000140BC15C0_String(const wchar_t* szFormat, ...)
{
    pData = szBuffer;
    nSize = 0;
    nCapacity = 0x800000000000000fULL;
    pData[0] = 0;
    va_list pArgs;
    va_start(pArgs, szFormat);
    sub_0000000140BC1720(this, szFormat, pArgs);
}
