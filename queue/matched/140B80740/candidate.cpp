// Formats into a growable string buffer; when formatting fails or the buffer could not grow, frees the buffer, empties
// it and returns error code 0x1B, otherwise 0.
typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

typedef void (*Free_140B80740)(void* pMemory);
extern Free_140B80740 gpfn_0000000141997548;   // 0x0000000141997548

struct StringBuffer_140B80740
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Writer_140B96730
{
    void* pStream;                          // 0x00
    bool bError;                            // 0x08
};

int sub_0000000140B96730(char chValue, Writer_140B96730* pContext);   // 0x0000000140B96730
int sub_0000000140B95C70(Writer_140B96730* pContext, int (*pfnWrite)(char, Writer_140B96730*), const char* szFormat, va_list args);   // 0x0000000140B95C70
// iblis: differs the formatter passes its first argument through to the put callback untouched; this caller hands it a string writer, not a FILE

inline int Format(Writer_140B96730* pContext, const char* szFormat, va_list args)
{
    if (sub_0000000140B95C70(pContext, sub_0000000140B96730, szFormat, args) == -1 || pContext->bError)
    {
        StringBuffer_140B80740* pFailed = (StringBuffer_140B80740*)pContext->pStream;
        gpfn_0000000141997548(pFailed->pData);
        pFailed->pData = nullptr;
        pFailed->nCapacity = 0;
        pFailed->nLength = 0;
        return 1;
    }
    return 0;
}

// 0x0000000140B80740
int sub_0000000140B80740(StringBuffer_140B80740* pBuffer, const char* szFormat, ...)
{
    Writer_140B96730 tContext;
    tContext.pStream = pBuffer;
    tContext.bError = false;
    va_list args;
    __va_start(&args, szFormat);
    return Format(&tContext, szFormat, args) ? 0x1B : 0;
}
