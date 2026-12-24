struct SecHandle_1413ABDD0
{
    unsigned long long dwLower;
    unsigned long long dwUpper;
};

typedef int (*QueryContextAttributesFn)(SecHandle_1413ABDD0* phContext, unsigned long ulAttribute, void* pBuffer);

struct SecurityFunctionTable_1413ABDD0
{
    char aPad00[0x58];
    QueryContextAttributesFn QueryContextAttributesA;   // +0x58
};

struct Library_1413AE050
{
    void* p00;
    SecurityFunctionTable_1413ABDD0* pTable;    // +0x08
};

struct SchannelContext_1413ABDD0
{
    char aPad00[0x50];
    SecHandle_1413ABDD0 hContext;   // +0x50
};

Library_1413AE050* sub_00000001413AE050();   // 0x00000001413AE050
struct Filter_1413B03F0;
void sub_00000001413B03F0(Filter_1413B03F0* pThis, int nLevel, const char* szText);   // 0x00000001413B03F0

// 0x00000001413ABDD0
void* sub_00000001413ABDD0(SchannelContext_1413ABDD0* pSsl)
{
    if (pSsl->hContext.dwLower == 0 && pSsl->hContext.dwUpper == 0)
    {
        sub_00000001413B03F0((Filter_1413B03F0*)pSsl, 1, "schannel context is not initialized");
        return nullptr;
    }

    void* pCert = nullptr;
    if (sub_00000001413AE050()->pTable->QueryContextAttributesA(&pSsl->hContext, 0x53, &pCert) != 0)
    {
        sub_00000001413B03F0((Filter_1413B03F0*)pSsl, 1, "schannel error querying remote certificate");
        return nullptr;
    }

    return pCert;
}
