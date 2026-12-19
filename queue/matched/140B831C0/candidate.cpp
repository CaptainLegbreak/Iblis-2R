extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
extern const char g_000000014171D2C4[];   // 0x000000014171D2C4

// Copies a path, drops surrounding double quotes and one trailing slash. A path that does not start with a slash
// is replaced by a copy of the default path.
// 0x0000000140B831C0
char* sub_0000000140B831C0(const char* szPath)
{
    char* szCopy = gpfn_0000000141997938(szPath);
    if (!szCopy)
        return szCopy;
    unsigned long long nLength = strlen(szCopy);
    if (szCopy[0] == '"')
    {
        memcpy(szCopy, szCopy + 1, nLength);
        --nLength;
    }
    if (nLength && szCopy[nLength - 1] == '"')
    {
        szCopy[nLength - 1] = 0;
        --nLength;
    }
    if (szCopy[0] != '/')
    {
        gpfn_0000000141997548(szCopy);
        return gpfn_0000000141997938(g_000000014171D2C4);
    }
    if (nLength && szCopy[nLength - 1] == '/')
        szCopy[nLength - 1] = 0;
    return szCopy;
}
