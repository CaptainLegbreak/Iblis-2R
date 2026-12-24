typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
typedef char* (*D2StrdupCallback)(const char* szString);
typedef void (*FreeFunc)(void* pMemory);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Link_140B2C4C0
{
    void* pFirst;
    void* pSecond;
};

struct Source_140B2C4C0
{
    char* szName;                       // 0x00
    void* p08;                          // 0x08
    int nFlags;                         // 0x10
    int n14;
    Link_140B2C4C0* pLink;              // 0x18
    int nValue;                         // 0x20
    int n24;
    Link_140B2C4C0 tLink;               // 0x28
};

void* sub_0000000140B2C370(Source_140B2C4C0* pSource, int nArg);   // 0x0000000140B2C370

// Builds a temporary named source around one value, runs 0x140B2C370 on it, frees it and returns the result.
// 0x0000000140B2C4C0
void* sub_0000000140B2C4C0(void* pUnused, const int* pValue, const char* szName, int nArg)
{
    Source_140B2C4C0* pSource = static_cast<Source_140B2C4C0*>(gpfn_00000001418A8548(sizeof(Source_140B2C4C0)));
    if (!pSource)
        return nullptr;
    char* szCopy = gpfn_00000001418A8DF8(szName);
    if (!szCopy)
    {
        gpfn_00000001418A86E8(pSource);
        return nullptr;
    }
    pSource->nValue = *pValue;
    pSource->p08 = nullptr;
    pSource->pLink = &pSource->tLink;
    pSource->szName = szCopy;
    pSource->nFlags = 0x40002;
    pSource->pLink->pFirst = &pSource->nValue;
    pSource->pLink->pSecond = nullptr;
    void* pResult = sub_0000000140B2C370(pSource, nArg);
    gpfn_00000001418A86E8(szCopy);
    gpfn_00000001418A86E8(pSource);
    return pResult;
}
