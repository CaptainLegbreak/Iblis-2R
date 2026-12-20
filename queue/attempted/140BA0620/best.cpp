extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)

char* sub_00000001415898F0(const char* szString, int nChar);
// iblis: differs the wrapper returns the found character's address
void sub_00000001415899BC(char* szDest, const char* szSrc, unsigned long long nCount);
// iblis: differs typed arguments for the multibyte bounded copy

typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
typedef void* (*AllocFunc_140BA0620)(unsigned long long nSize);
extern AllocFunc_140BA0620 gpfn_0000000141998558;   // 0x0000000141998558
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct PathParts_140BA0620
{
    char* szName;
    int nNameLength;
    char* szDirectory;
    int nDirectoryLength;
    char* szExtra;
    int nExtraLength;
    int bValid;
};

inline const char* FindLastSlash_140BA0620(const char* szPath)
{
    const char* pSlash = sub_00000001415898F0(szPath, '\\');
    if (pSlash)
        return pSlash;
    return sub_00000001415898F0(szPath, '/');
}

// Splits a path into its file name and directory and copies a second string; returns 0x1B on any failure.
// 0x0000000140BA0620
int sub_0000000140BA0620(const char* szPath, const char* szExtra, PathParts_140BA0620* pParts)
{
    *pParts = {};
    if (szPath)
    {
        const char* pSlash = FindLastSlash_140BA0620(szPath);
        const char* szFile = pSlash ? pSlash + 1 : szPath;
        unsigned long long nDirectory = pSlash ? pSlash - szPath : 0;
        char* szName = gpfn_0000000141997938(szFile);
        if (szName)
        {
            pParts->szName = szName;
            pParts->nNameLength = static_cast<int>(strlen(szName));
            char* szDirectory = static_cast<char*>(gpfn_0000000141998558(nDirectory + 1));
            if (szDirectory)
            {
                if (!pSlash)
                    szPath = g_00000001415F6C40;
                sub_00000001415899BC(szDirectory, szPath, nDirectory);
                szDirectory[nDirectory] = 0;
                pParts->szDirectory = szDirectory;
                pParts->nDirectoryLength = static_cast<int>(nDirectory);
                if (szExtra)
                {
                    char* szCopy = gpfn_0000000141997938(szExtra);
                    if (szCopy)
                    {
                        pParts->szExtra = szCopy;
                        pParts->nExtraLength = static_cast<int>(strlen(szCopy));
                        pParts->bValid = 1;
                        return 0;
                    }
                }
            }
        }
    }
    return 0x1B;
}
