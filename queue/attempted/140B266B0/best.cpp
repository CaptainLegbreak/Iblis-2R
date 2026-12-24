extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)

char* sub_00000001414FB1D0(const char* szString, int nChar);
// iblis: differs the wrapper returns the found character's address
void sub_00000001414FB29C(char* szDest, const char* szSrc, unsigned long long nCount);
// iblis: differs typed arguments for the multibyte bounded copy

typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8
typedef void* (*AllocFunc_140B266B0)(unsigned long long nSize);
extern AllocFunc_140B266B0 gpfn_00000001418A8548;   // 0x00000001418A8548
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct PathParts_140B266B0
{
    char* szName;
    int nNameLength;
    char* szDirectory;
    int nDirectoryLength;
    char* szExtra;
    int nExtraLength;
    int bValid;
};

inline const char* FindLastSlash_140B266B0(const char* szPath)
{
    const char* pSlash = sub_00000001414FB1D0(szPath, '\\');
    if (pSlash)
        return pSlash;
    return sub_00000001414FB1D0(szPath, '/');
}

// Splits a path into its file name and directory and copies a second string; returns 0x1B on any failure.
// 0x0000000140B266B0
int sub_0000000140B266B0(const char* szPath, const char* szExtra, PathParts_140B266B0* pParts)
{
    *pParts = {};
    if (szPath)
    {
        const char* pSlash = FindLastSlash_140B266B0(szPath);
        const char* szFile = pSlash ? pSlash + 1 : szPath;
        unsigned long long nDirectory = pSlash ? pSlash - szPath : 0;
        char* szName = gpfn_00000001418A8DF8(szFile);
        if (szName)
        {
            pParts->szName = szName;
            pParts->nNameLength = static_cast<int>(strlen(szName));
            char* szDirectory = static_cast<char*>(gpfn_00000001418A8548(nDirectory + 1));
            if (szDirectory)
            {
                if (!pSlash)
                    szPath = g_0000000141568C30;
                sub_00000001414FB29C(szDirectory, szPath, nDirectory);
                szDirectory[nDirectory] = 0;
                pParts->szDirectory = szDirectory;
                pParts->nDirectoryLength = static_cast<int>(nDirectory);
                if (szExtra)
                {
                    char* szCopy = gpfn_00000001418A8DF8(szExtra);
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
