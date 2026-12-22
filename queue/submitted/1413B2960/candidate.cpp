// The Bonjour client stub (Apple's mDNSResponder, dnssd_clientstub, Apache License 2.0): takes the three names out of a
// registration reply and hands them to the caller's function, or logs that the daemon's answer can't be read.
void sub_00000001413B0D60(void* pUnused, const char* pFormat, ...);   // 0x00000001413B0D60
#define syslog(priority, ...) sub_00000001413B0D60((void*)(priority), __VA_ARGS__)

struct Service_1413B2960;
typedef void (*RegisterReply_1413B2960)(Service_1413B2960* pService, unsigned int nFlags, int nError, const char* szName, const char* szType, const char* szDomain, void* pContext);
struct Service_1413B2960
{
    char p00[0x48];
    RegisterReply_1413B2960 pfnReply;       // 0x48
    void* pContext;                         // 0x50
};
struct ReplyHeader_1413B2960
{
    char p00[0x1C];
    unsigned int nFlags;                    // 0x1C
    unsigned int nInterface;                // 0x20
    int nError;                             // 0x24
};

// Copies one zero-terminated string out of the reply; clears *ppData when it doesn't fit or the reply ends first.
static int GetString_1413B2960(const char** ppData, const char* const pEnd, char* pBuffer, int nSize)
{
    if (!*ppData)
    {
        *pBuffer = 0;
        return -1;
    }
    char* const pLimit = pBuffer + nSize;
    while (*ppData < pEnd && pBuffer < pLimit)
    {
        const char c = *pBuffer++ = *(*ppData)++;
        if (c == 0)
            return 0;
    }
    if (pBuffer == pLimit)
        --pBuffer;
    *pBuffer = 0;
    *ppData = 0;
    return -1;
}

// 0x00000001413B2960
void sub_00000001413B2960(Service_1413B2960* pService, const ReplyHeader_1413B2960* pHeader, const char* pData, const char* const pEnd)
{
    char szName[256];
    char szType[1009];
    char szDomain[1009];
    GetString_1413B2960(&pData, pEnd, szName, 256);
    GetString_1413B2960(&pData, pEnd, szType, 1009);
    GetString_1413B2960(&pData, pEnd, szDomain, 1009);
    if (!pData)
        syslog(5000, "dnssd_clientstub handle_regservice_response: error reading result from daemon");
    else
        pService->pfnReply(pService, pHeader->nFlags, pHeader->nError, szName, szType, szDomain, pService->pContext);
}
