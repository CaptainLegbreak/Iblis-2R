// 0x00000001403E2790  formats into a 100-character buffer (vsnprintf-style, 0x14122A5C0) and returns the buffer
// D2R-only: a printf-style helper writing into the caller's char[100].
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_000000014122A5C0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, va_list args);   // 0x000000014122A5C0

// 0x00000001403E2790
char* sub_00000001403E2790(char* szBuffer, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_000000014122A5C0(szBuffer, 100, szFormat, args);
    return szBuffer;
}
