extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(memcpy, strlen)

unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
void* sub_000000014097ED20(void* pThis, void* ppOut, const char* szFile);   // 0x000000014097ED20
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
void sub_0000000140BC70F0(char* szOut, unsigned long long nSize, const char* szName, unsigned long long nLength, const char* szExtension);   // 0x0000000140BC70F0

// The last slash or backslash of a path, or null.
__forceinline const char* FindLastSlash(const char* szPath)
{
    const char* pSlash = nullptr;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
            pSlash = szPath;
    }
    return pSlash;
}

// The dot that starts a file name's extension, or the end of the path. A dot that starts the name doesn't count.
__forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bNameStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bNameStart = true;
        }
        else if (*szPath == '.' && !bNameStart)
            pDot = szPath;
        else
            bNameStart = false;
    }
    return pDot ? pDot : szPath;
}

__forceinline unsigned long long BoundedLength(const char* szText, unsigned long long nMax)
{
    const char* pEnd = szText + nMax;
    const char* p = szText;
    while (p < pEnd && *p)
        ++p;
    return p - szText;
}

__forceinline void CopyText(char* szDest, unsigned long long nSize, const char* pText, unsigned long long nLength)
{
    if (nSize)
    {
        unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szDest, pText, nCopy);
        szDest[nCopy] = 0;
    }
}

// The folder part of a path, without its last slash; empty when the path has none.
__forceinline void GetFolder(char* szOut, unsigned long long nSize, const char* szPath)
{
    const char* pSlash = FindLastSlash(szPath);
    if (pSlash)
        CopyText(szOut, nSize, szPath, BoundedLength(szPath, pSlash - szPath));
    else
        *szOut = 0;
}

__forceinline const char* GetFileName(const char* szPath)
{
    const char* pSlash = FindLastSlash(szPath);
    return pSlash ? pSlash + 1 : szPath;
}

__forceinline void RemoveExtension(char* szOut, unsigned long long nSize, const char* szPath)
{
    sub_0000000140BC70F0(szOut, nSize, szPath, FindExtension(szPath) - szPath, "");
}

// A name's FNV-1a hash.
struct NameHash
{
    unsigned int nHash;

    __forceinline NameHash() : nHash(0x811C9DC5) {}
    __forceinline explicit NameHash(unsigned int nValue) : nHash(nValue) {}
    __forceinline NameHash(const NameHash& tOther) : nHash(tOther.nHash) {}
};

// Hashes a terminated text on from tHash; the first step is inlined here, the rest recurses.
__forceinline NameHash HashText(const char* szText, const NameHash& tHash)
{
    if (*szText)
    {
        unsigned int nValue = (unsigned char)*szText;
        nValue ^= tHash.nHash;
        return NameHash(sub_00000001402C2400(szText + 1, nValue * 0x1000193));
    }
    return tHash;
}

// Opens the "combined.animations" file that sits beside an animation, and gives the hash of the animation's own name.
// 0x000000014097EB00
void* sub_000000014097EB00(void* pThis, void* ppOut, const char* szPath, void* pUnused, unsigned int* pNameHash)
{
    char szCombined[0x30C];
    char szName[0x30C];
    GetFolder(szCombined, 0x30C, szPath);
    sub_0000000140BC6E70(szCombined, 0x30C, szCombined, "combined.animations");
    const char* szFile = GetFileName(szPath);
    CopyText(szName, 0x30C, szFile, strlen(szFile));
    RemoveExtension(szName, 0x30C, szName);
    *pNameHash = HashText(szName, NameHash()).nHash;
    sub_000000014097ED20(pThis, ppOut, szCombined);
    return ppOut;
}
