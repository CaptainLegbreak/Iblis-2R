// Normalized name of a texture: the file name without folders, extension and "_hd", in lower case.
#include <string.h>
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the string assign, as the other units declare it; the operator= name comes from a wrong address comment in one unit

// Where the extension of a path begins, or its end.
inline char* FindExtension_14010E3D0(char* szPath)
{
    char* pDot = nullptr;
    bool bStart = true;
    char* p = szPath;
    for (; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*p == '.' && !bStart)
            pDot = p;
        else
            bStart = false;
    }
    return pDot ? pDot : p;
}
inline const char* FindFileName_14010E3D0(const char* szPath)
{
    const char* pSlash = nullptr;
    for (const char* p = szPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            pSlash = p;
    }
    return pSlash ? pSlash + 1 : szPath;
}
inline unsigned long long Length_14010E3D0(const char* sz) { return *sz ? strlen(sz) : 0; }

// Copies a text cut to the size of the buffer.
inline void CopyText_14010E3D0(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSource = strlen(szSource);
    const unsigned long long nLength = nSource < nSize - 1 ? nSource : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

// 0x000000014010E3D0
void sub_000000014010E3D0(const char* szPath, void* pName)
{
    char szName[0x9B];
    CopyText_14010E3D0(szName, szPath, sizeof(szName));
    *FindExtension_14010E3D0(szName) = 0;
    const unsigned long long nName = strlen(szName);
    if (szName[nName - 3] == '_' && szName[nName - 2] == 'h' && szName[nName - 1] == 'd')
        szName[nName - 3] = 0;
    for (char* p = szName; *p; ++p)
        *p = (unsigned char)(*p - 'A') <= 'Z' - 'A' ? *p + 0x20 : *p;
    const char* szFile = FindFileName_14010E3D0(szName);
    sub_0000000140069E00(pName, szFile, Length_14010E3D0(szFile));
}
