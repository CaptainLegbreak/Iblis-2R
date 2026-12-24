extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8

// Copies a path, drops surrounding double quotes and one trailing slash. A path that does not start with a slash
// is replaced by a copy of the default path.
// 0x0000000140B09250
char* sub_0000000140B09250(const char* szPath)
{
    char* szCopy = gpfn_00000001418A8DF8(szPath);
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
        gpfn_00000001418A86E8(szCopy);
        return gpfn_00000001418A8DF8("/");
    }
    if (nLength && szCopy[nLength - 1] == '/')
        szCopy[nLength - 1] = 0;
    return szCopy;
}
