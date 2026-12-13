typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

struct sub_0000000140B966A0_Buffer
{
    char* pWrite;                                    // +0x00
    unsigned long long nCount;                       // +0x08
    unsigned long long nCapacity;                    // +0x10
};

int sub_0000000140B966A0(char c, sub_0000000140B966A0_Buffer* pBuffer);   // 0x0000000140B966A0
typedef int (*PutFn)(char c, sub_0000000140B966A0_Buffer* pBuffer);
int sub_0000000140B95C70(sub_0000000140B966A0_Buffer* pBuffer, PutFn pfnPut, const char* szFormat, va_list args);   // 0x0000000140B95C70
// iblis: differs the formatter's first argument is an opaque output sink: a FILE* for the fputc caller, a bounded buffer here

// snprintf-style formatter: formats into a bounded buffer one character at a time, then terminates the string,
// on the last byte when the buffer filled up. Returns the formatter's count, or -1 on failure.
// 0x0000000140B966C0
int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...)
{
    va_list args;
    __va_start(&args, szFormat);
    sub_0000000140B966A0_Buffer buffer;
    buffer.pWrite = pBuffer;
    buffer.nCount = 0;
    buffer.nCapacity = nCapacity;
    int nResult = sub_0000000140B95C70(&buffer, sub_0000000140B966A0, szFormat, args);
    if (nResult != -1 && buffer.nCapacity)
    {
        if (buffer.nCapacity == buffer.nCount)
            buffer.pWrite[-1] = 0;
        else
            *buffer.pWrite = 0;
    }
    return nResult;
}
