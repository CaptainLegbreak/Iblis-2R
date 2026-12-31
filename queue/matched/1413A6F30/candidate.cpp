extern "C" char* strchr(char*, int);   // 0x00000001414E0E28
extern "C" unsigned long long strlen(const char* pszText);
extern "C" char* strcat(char* pszTo, const char* pszFrom);
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);
#pragma intrinsic(strlen, strcat, memcpy)

extern "C" __declspec(dllimport) int __stdcall GetLocaleInfoA(unsigned long nLocale, unsigned long nType, char* szData, int nData);

struct RegionEntry
{
    const unsigned int nHostId;             // 0x00
    const char* const pszName;              // 0x08
};

struct LanguageEntry
{
    const unsigned int nRegions;            // 0x00
    const RegionEntry* const pRegions;      // 0x08
};

// 0x000000014161F4D0
extern const LanguageEntry g_000000014161F4D0[];   // the locale names of each Windows language, 0x8D of them
static const unsigned int kLanguageCount = 0x8D;

static __forceinline const char* FindName(const LanguageEntry* pLanguage, unsigned int nHostId)
{
    unsigned int i;
    for (i = 0; i <= pLanguage->nRegions; i++)
    {
        if (pLanguage->pRegions[i].nHostId == nHostId)
            return pLanguage->pRegions[i].pszName;
    }
    return pLanguage->pRegions[0].pszName;
}

// Turns a Windows locale number into a POSIX locale name such as "en_US", asking Windows first and the table of
// known names after that. Returns the length of the name, or -1.
// 0x00000001413A6F30
int sub_00000001413A6F30(unsigned int nHostId, char* pszName, int nCapacity, int* pStatus)
{
    unsigned short nLanguage;
    unsigned int nIndex;
    signed char bLookup = 1;
    const char* pszFound = nullptr;
    int nRet = 0;
    char szLocale[157];

    if (nHostId & 1)
    {
        nRet = GetLocaleInfoA(nHostId, 0x5C, szLocale, 157);
        if (nRet > 1)
        {
            // A name with a variant, such as "es-ES_tradnl", is looked up in the table as well.
            char* p = strchr(szLocale, '_');
            if (p)
            {
                *p = 0;
                nRet = (int)strlen(szLocale);
            }
            else
            {
                bLookup = 0;
            }
            p = szLocale;
            while (*p)
            {
                if (*p == '-')
                    *p = '_';
                p++;
            }
            if (nRet >= 3)
            {
                if (szLocale[0] == 'q' && szLocale[1] == 'u' && szLocale[2] == 'z')
                {
                    szLocale[2] = 0;
                    strcat(szLocale, szLocale + 3);
                }
                else if (szLocale[0] == 'p' && szLocale[1] == 'r' && szLocale[2] == 's')
                {
                    szLocale[0] = 'f';
                    szLocale[1] = 'a';
                    szLocale[2] = 0;
                    strcat(szLocale, szLocale + 3);
                }
            }
            pszFound = szLocale;
        }
    }

    if (bLookup)
    {
        const char* pszCandidate = nullptr;
        nLanguage = (unsigned short)(0x03FF & nHostId);
        for (nIndex = 0; nIndex < kLanguageCount; nIndex++)
        {
            if (nLanguage == g_000000014161F4D0[nIndex].pRegions->nHostId)
            {
                pszCandidate = FindName(&g_000000014161F4D0[nIndex], nHostId);
                break;
            }
        }
        if (pszCandidate && (pszFound == nullptr || strlen(pszCandidate) > strlen(pszFound)))
            pszFound = pszCandidate;
    }

    if (pszFound)
    {
        int nLength = (int)strlen(pszFound);
        int nCopy = nLength <= nCapacity ? nLength : nCapacity;
        memcpy(pszName, pszFound, nCopy);
        if (nLength < nCapacity)
        {
            pszName[nLength] = 0;
            if (*pStatus == -124)
                *pStatus = 0;
        }
        else if (nLength == nCapacity)
        {
            *pStatus = -124;
        }
        else
        {
            *pStatus = 15;
        }
        return nLength;
    }

    *pStatus = 1;
    return -1;
}
