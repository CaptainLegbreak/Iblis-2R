struct SecHandle_14143AC00
{
    unsigned long long dwLower;
    unsigned long long dwUpper;
};

typedef int (*QueryContextAttributesFn)(SecHandle_14143AC00* phContext, unsigned long ulAttribute, void* pBuffer);

struct SecurityFunctionTable_14143AC00
{
    char aPad00[0x58];
    QueryContextAttributesFn QueryContextAttributesA;   // +0x58
};

struct Library_14143CEE0
{
    void* p00;
    SecurityFunctionTable_14143AC00* pTable;    // +0x08
};

struct SchannelContext_14143AC00
{
    char aPad00[0x50];
    SecHandle_14143AC00 hContext;   // +0x50
};

Library_14143CEE0* sub_000000014143CEE0();   // 0x000000014143CEE0
struct Filter_14143F280;
void sub_000000014143F280(Filter_14143F280* pThis, int nLevel, const char* szText);   // 0x000000014143F280

// 0x000000014143AC00
void* sub_000000014143AC00(SchannelContext_14143AC00* pSsl)
{
    if (pSsl->hContext.dwLower == 0 && pSsl->hContext.dwUpper == 0)
    {
        sub_000000014143F280((Filter_14143F280*)pSsl, 1, "schannel context is not initialized");
        return nullptr;
    }

    void* pCert = nullptr;
    if (sub_000000014143CEE0()->pTable->QueryContextAttributesA(&pSsl->hContext, 0x53, &pCert) != 0)
    {
        sub_000000014143F280((Filter_14143F280*)pSsl, 1, "schannel error querying remote certificate");
        return nullptr;
    }

    return pCert;
}
