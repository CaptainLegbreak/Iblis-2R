typedef char* va_list;
struct FILE;
extern "C" void __cdecl __va_start(va_list*, ...);
extern "C" int fputc(int c, FILE* stream);   // 0x0000000141588B98
typedef int (*PutFn)(int c, FILE* stream);
int sub_0000000140B95C70(FILE* stream, PutFn pfnPut, const char* szFormat, va_list args);   // 0x0000000140B95C70

// 0x0000000140B96840
int sub_0000000140B96840(FILE* stream, const char* szFormat, ...)
{
    va_list args;
    __va_start(&args, szFormat);
    return sub_0000000140B95C70(stream, fputc, szFormat, args);
}
