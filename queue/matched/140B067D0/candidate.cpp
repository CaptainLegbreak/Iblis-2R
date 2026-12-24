// Formats into a growable string buffer; when formatting fails or the buffer could not grow, frees the buffer, empties
// it and returns error code 0x1B, otherwise 0.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct StringBuffer_140B067D0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Writer_140B1C7C0
{
    void* pStream;                          // 0x00
    bool bError;                            // 0x08
};

int sub_0000000140B1C7C0(char chValue, Writer_140B1C7C0* pContext);   // 0x0000000140B1C7C0
int sub_0000000140B1BD00(Writer_140B1C7C0* pContext, int (*pfnWrite)(char, Writer_140B1C7C0*), const char* szFormat, va_list args);   // 0x0000000140B1BD00
// iblis: differs the formatter passes its first argument through to the put callback untouched; this caller hands it a string writer, not a FILE

inline int Format(Writer_140B1C7C0* pContext, const char* szFormat, va_list args)
{
    if (sub_0000000140B1BD00(pContext, sub_0000000140B1C7C0, szFormat, args) == -1 || pContext->bError)
    {
        StringBuffer_140B067D0* pFailed = (StringBuffer_140B067D0*)pContext->pStream;
        gpfn_00000001418A86E8(pFailed->pData);
        pFailed->pData = nullptr;
        pFailed->nCapacity = 0;
        pFailed->nLength = 0;
        return 1;
    }
    return 0;
}

// 0x0000000140B067D0
int sub_0000000140B067D0(StringBuffer_140B067D0* pBuffer, const char* szFormat, ...)
{
    Writer_140B1C7C0 tContext;
    tContext.pStream = pBuffer;
    tContext.bError = false;
    va_list args;
    __va_start(&args, szFormat);
    return Format(&tContext, szFormat, args) ? 0x1B : 0;
}
