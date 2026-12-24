typedef char* va_list;
struct FILE;
extern "C" void __cdecl __va_start(va_list*, ...);
extern "C" int fputc(int c, FILE* stream);   // 0x00000001414FA478
typedef int (*PutFn)(int c, FILE* stream);
int sub_0000000140B1BD00(FILE* stream, PutFn pfnPut, const char* szFormat, va_list args);   // 0x0000000140B1BD00

// 0x0000000140B1C8D0
int sub_0000000140B1C8D0(FILE* stream, const char* szFormat, ...)
{
    va_list args;
    __va_start(&args, szFormat);
    return sub_0000000140B1BD00(stream, fputc, szFormat, args);
}
