// Builds an empty short string and then fills it from a format and its arguments.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

struct String_140035890;
void sub_0000000140BC1690(String_140035890* pString, const char* pFormat, void* pArgs);   // 0x0000000140BC1690

struct String_0000000140BC1560
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x10];   // 0x18

    String_0000000140BC1560(const char* szFormat, ...);
};

// 0x0000000140BC1560
String_0000000140BC1560::String_0000000140BC1560(const char* szFormat, ...)
{
    pData = aBuffer;
    nSize = 0;
    nCapacity = 0x800000000000000full;
    pData[0] = 0;
    va_list args;
    __va_start(&args, szFormat);
    sub_0000000140BC1690((String_140035890*)this, szFormat, (void*)args);
}
