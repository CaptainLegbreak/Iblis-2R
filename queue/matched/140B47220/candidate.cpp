// Builds an empty short string and then fills it from a format and its arguments.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

struct String_1400357E0;
void sub_0000000140B47350(String_1400357E0* pString, const char* pFormat, void* pArgs);   // 0x0000000140B47350

struct String_0000000140B47220
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x10];   // 0x18

    String_0000000140B47220(const char* szFormat, ...);
};

// 0x0000000140B47220
String_0000000140B47220::String_0000000140B47220(const char* szFormat, ...)
{
    pData = aBuffer;
    nSize = 0;
    nCapacity = 0x800000000000000full;
    pData[0] = 0;
    va_list args;
    __va_start(&args, szFormat);
    sub_0000000140B47350((String_1400357E0*)this, szFormat, (void*)args);
}
