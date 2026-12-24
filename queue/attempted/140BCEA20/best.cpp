extern void* g_00000001416DE220[];   // 0x00000001416DE220
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
int sub_0000000140B4BC10(const char* szFirst, const char* szSecond);   // 0x0000000140B4BC10

struct Package_140BCEA20
{
    char aUnk00[0x10];
    const char* szName;                 // 0x10
    char aUnk18[0x50];
    bool bLoaded;                       // 0x68
    char aUnk69[0xda8 - 0x69];
    bool bValid;                        // 0xDA8
    char aUnkDA9[7];
};

struct Entry_140BCEA20
{
    unsigned long long nMajor;          // 0x00
    unsigned int nPatch;                // 0x08
    unsigned int nMinor;                // 0x0C
    char aUnk10[0x60];
    unsigned long long nPackage;        // 0x70
    bool bActive;                       // 0x78
    char aUnk79[0x17];
    bool bHasVersion;                   // 0x90
    char aUnk91[7];
};

struct Context_140BCEA20
{
    char aUnk00[0x1e188];
    Entry_140BCEA20* pEntries;          // 0x1E188
    char aUnk1E190[0xd3b18 - 0x1e190];
    Package_140BCEA20* pPackages;       // 0xD3B18
};

struct Metadata_140BCEA20
{
    void* pData;
    Metadata_140BCEA20() : pData(0) {}
    ~Metadata_140BCEA20() { sub_0000000140A02FE0(this); }
};

struct Version_140BCEA20
{
    const void* pVtbl;
    Metadata_140BCEA20 tMetadata;
    unsigned int aHasBits[1];
    int nCachedSize;
    unsigned int nMajor;
    unsigned int nMinor;
    unsigned int nPatch;
    Version_140BCEA20() : nCachedSize(0) { aHasBits[0] = 0; }
    ~Version_140BCEA20() { pVtbl = g_00000001416DE220; }
};

inline bool IsUsable(Context_140BCEA20* pContext, Entry_140BCEA20* pEntry)
{
    if (!pEntry->bHasVersion || !pEntry->bActive)
        return false;
    return pContext->pPackages[pEntry->nPackage].bValid && pContext->pPackages[pEntry->nPackage].bLoaded;
}

template <class T, class U> inline int Order(const T& a, const U& b)
{
    if (a < b)
        return 0;
    return (a != b) + 1;
}

inline int CompareVersion(const Version_140BCEA20& version, const Entry_140BCEA20* pEntry)
{
    int nResult = 0;
    if (pEntry->bHasVersion)
    {
        nResult = Order(version.nMajor, pEntry->nMajor);
        if (nResult == 1)
        {
            nResult = Order(version.nMinor, pEntry->nMinor);
            if (nResult == 1)
                nResult = Order(version.nPatch, pEntry->nPatch);
        }
    }
    return nResult;
}

// 0x0000000140BCEA20
int sub_0000000140BCEA20(Context_140BCEA20* pContext, const unsigned long long& nFirst, unsigned long long nSecond)
{
    Entry_140BCEA20* pFirst = &pContext->pEntries[nFirst];
    if (!IsUsable(pContext, pFirst))
        return 2;
    Entry_140BCEA20* pSecond = &pContext->pEntries[nSecond];
    int nResult = 0;
    if (IsUsable(pContext, pSecond))
        nResult = Order(sub_0000000140B4BC10(pContext->pPackages[pFirst->nPackage].szName,
                                             pContext->pPackages[pSecond->nPackage].szName), 0);
    if (nResult != 1)
        return nResult;
    Version_140BCEA20 version;
    version.nMajor = (unsigned int)pFirst->nMajor;
    version.aHasBits[0] |= 1;
    version.nMinor = pFirst->nMinor;
    version.aHasBits[0] |= 2;
    version.nPatch = pFirst->nPatch;
    version.aHasBits[0] |= 4;
    return CompareVersion(version, pSecond);
}
