typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
typedef char* (*D2StrdupCallback)(const char* szString);
typedef void (*D2Callback140B76800)(void* pMemory);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
extern D2Callback140B76800 gpfn_0000000141997548;   // 0x0000000141997548

struct Link_140BA6430
{
    void* pFirst;
    void* pSecond;
};

struct Source_140BA6430
{
    char* szName;                       // 0x00
    void* p08;                          // 0x08
    int nFlags;                         // 0x10
    int n14;
    Link_140BA6430* pLink;              // 0x18
    int nValue;                         // 0x20
    int n24;
    Link_140BA6430 tLink;               // 0x28
};

void* sub_0000000140BA62E0(Source_140BA6430* pSource, int nArg);   // 0x0000000140BA62E0

// Builds a temporary named source around one value, runs 0x140BA62E0 on it, frees it and returns the result.
// 0x0000000140BA6430
void* sub_0000000140BA6430(void* pUnused, const int* pValue, const char* szName, int nArg)
{
    Source_140BA6430* pSource = static_cast<Source_140BA6430*>(gpfn_0000000141998558(sizeof(Source_140BA6430)));
    if (!pSource)
        return nullptr;
    char* szCopy = gpfn_0000000141997938(szName);
    if (!szCopy)
    {
        gpfn_0000000141997548(pSource);
        return nullptr;
    }
    pSource->nValue = *pValue;
    pSource->p08 = nullptr;
    pSource->pLink = &pSource->tLink;
    pSource->szName = szCopy;
    pSource->nFlags = 0x40002;
    pSource->pLink->pFirst = &pSource->nValue;
    pSource->pLink->pSecond = nullptr;
    void* pResult = sub_0000000140BA62E0(pSource, nArg);
    gpfn_0000000141997548(szCopy);
    gpfn_0000000141997548(pSource);
    return pResult;
}
