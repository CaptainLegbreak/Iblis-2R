// Formats into a new heap string (an asprintf over a va_list): returns the string, a copy of "" when nothing was
// written, or null when formatting failed or the buffer could not grow.
typedef char* va_list;

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8

struct StringBuffer_140B1C800
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long nLimit;              // 0x18
};

struct Writer_140B1C7C0
{
    void* pStream;                          // 0x00
    bool bError;                            // 0x08
};

int sub_0000000140B1C7C0(char chValue, Writer_140B1C7C0* pContext);   // 0x0000000140B1C7C0
int sub_0000000140B1BD00(Writer_140B1C7C0* pContext, int (*pfnWrite)(char, Writer_140B1C7C0*), const char* szFormat, va_list args);   // 0x0000000140B1BD00
// iblis: differs the formatter passes its first argument through to the put callback untouched; this caller hands it a string writer, not a FILE

inline void Init_140B1C800(StringBuffer_140B1C800* pBuffer, unsigned long long nLimit)
{
    pBuffer->pData = nullptr;
    pBuffer->nLength = 0;
    pBuffer->nCapacity = 0;
    pBuffer->nLimit = nLimit;
}

// 0x0000000140B1C800
char* sub_0000000140B1C800(const char* szFormat, va_list args)
{
    StringBuffer_140B1C800 tBuffer;
    Writer_140B1C7C0 tWriter;
    tWriter.pStream = &tBuffer;
    tWriter.bError = false;
    Init_140B1C800((StringBuffer_140B1C800*)tWriter.pStream, 8000000);

    int nResult = sub_0000000140B1BD00(&tWriter, sub_0000000140B1C7C0, szFormat, args);
    if (nResult == -1 || tWriter.bError)
    {
        StringBuffer_140B1C800* pFailed = (StringBuffer_140B1C800*)tWriter.pStream;
        gpfn_00000001418A86E8(pFailed->pData);
        pFailed->pData = nullptr;
        pFailed->nCapacity = 0;
        pFailed->nLength = 0;
        return nullptr;
    }
    StringBuffer_140B1C800* pDone = (StringBuffer_140B1C800*)tWriter.pStream;
    if (pDone->nLength)
        return pDone->pData;
    return gpfn_00000001418A8DF8("");
}
