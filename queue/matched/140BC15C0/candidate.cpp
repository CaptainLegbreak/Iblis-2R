typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) ((void)(__va_start(&ap, x)))

struct Array_A2CEF0;
void sub_0000000140BC1720(Array_A2CEF0* pString, const wchar_t* pFormat, void* pArgs);   // 0x0000000140BC1720

struct Array_A2CEF0
{
    wchar_t* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    wchar_t szBuffer[8];

    Array_A2CEF0(const wchar_t* szFormat, ...);
};

// 0x0000000140BC15C0
Array_A2CEF0::Array_A2CEF0(const wchar_t* szFormat, ...)
{
    pData = szBuffer;
    nSize = 0;
    nCapacity = 0x800000000000000fULL;
    pData[0] = 0;
    va_list pArgs;
    va_start(pArgs, szFormat);
    sub_0000000140BC1720(this, szFormat, (void*)pArgs);
}
