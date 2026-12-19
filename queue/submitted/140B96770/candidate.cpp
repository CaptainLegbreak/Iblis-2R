// Formats into a new heap string (an asprintf over a va_list): returns the string, a copy of "" when nothing was
// written, or null when formatting failed or the buffer could not grow.
typedef char* va_list;

typedef void (*Free_140B96770)(void* pMemory);
extern Free_140B96770 gpfn_0000000141997548;   // 0x0000000141997548
typedef char* (*Strdup_140B96770)(const char* szString);
extern Strdup_140B96770 gpfn_0000000141997938;   // 0x0000000141997938
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct StringBuffer_140B96770
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long nLimit;              // 0x18
};

struct Writer_140B96730
{
    void* pStream;                          // 0x00
    bool bError;                            // 0x08
};

int sub_0000000140B96730(char chValue, Writer_140B96730* pContext);   // 0x0000000140B96730
int sub_0000000140B95C70(Writer_140B96730* pContext, int (*pfnWrite)(char, Writer_140B96730*), const char* szFormat, va_list args);   // 0x0000000140B95C70
// iblis: differs the formatter passes its first argument through to the put callback untouched; this caller hands it a string writer, not a FILE

inline void Init_140B96770(StringBuffer_140B96770* pBuffer, unsigned long long nLimit)
{
    pBuffer->pData = nullptr;
    pBuffer->nLength = 0;
    pBuffer->nCapacity = 0;
    pBuffer->nLimit = nLimit;
}

// 0x0000000140B96770
char* sub_0000000140B96770(const char* szFormat, va_list args)
{
    StringBuffer_140B96770 tBuffer;
    Writer_140B96730 tWriter;
    tWriter.pStream = &tBuffer;
    tWriter.bError = false;
    Init_140B96770((StringBuffer_140B96770*)tWriter.pStream, 8000000);

    int nResult = sub_0000000140B95C70(&tWriter, sub_0000000140B96730, szFormat, args);
    if (nResult == -1 || tWriter.bError)
    {
        StringBuffer_140B96770* pFailed = (StringBuffer_140B96770*)tWriter.pStream;
        gpfn_0000000141997548(pFailed->pData);
        pFailed->pData = nullptr;
        pFailed->nCapacity = 0;
        pFailed->nLength = 0;
        return nullptr;
    }
    StringBuffer_140B96770* pDone = (StringBuffer_140B96770*)tWriter.pStream;
    if (pDone->nLength)
        return pDone->pData;
    return gpfn_0000000141997938(g_00000001415F6C40);
}
