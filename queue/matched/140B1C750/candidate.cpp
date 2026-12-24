typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

struct sub_0000000140B1C730_Buffer
{
    char* pWrite;                                    // +0x00
    unsigned long long nCount;                       // +0x08
    unsigned long long nCapacity;                    // +0x10
};

int sub_0000000140B1C730(char c, sub_0000000140B1C730_Buffer* pBuffer);   // 0x0000000140B1C730
typedef int (*PutFn)(char c, sub_0000000140B1C730_Buffer* pBuffer);
int sub_0000000140B1BD00(sub_0000000140B1C730_Buffer* pBuffer, PutFn pfnPut, const char* szFormat, va_list args);   // 0x0000000140B1BD00
// iblis: differs the formatter's first argument is an opaque output sink: a FILE* for the fputc caller, a bounded buffer here

// snprintf-style formatter: formats into a bounded buffer one character at a time, then terminates the string,
// on the last byte when the buffer filled up. Returns the formatter's count, or -1 on failure.
// 0x0000000140B1C750
int sub_0000000140B1C750(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...)
{
    va_list args;
    __va_start(&args, szFormat);
    sub_0000000140B1C730_Buffer buffer;
    buffer.pWrite = pBuffer;
    buffer.nCount = 0;
    buffer.nCapacity = nCapacity;
    int nResult = sub_0000000140B1BD00(&buffer, sub_0000000140B1C730, szFormat, args);
    if (nResult != -1 && buffer.nCapacity)
    {
        if (buffer.nCapacity == buffer.nCount)
            buffer.pWrite[-1] = 0;
        else
            *buffer.pWrite = 0;
    }
    return nResult;
}
