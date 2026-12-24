#include <string.h>

// the folders whose textures count as HD art: data/hd/character/, data/hd/objects/, data/hd/items/, data/hd/env/
extern const char* g_000000014166C598[4];   // 0x000000014166C598

struct Loader_1407DFDE0;

// The engine's own string helpers (inlined): find a character, and compare at most n characters.
inline const char* FindChar_1407DFDE0(const char* szText, char cWanted)
{
    for (char c = *szText; c != cWanted; c = *++szText)
    {
        if (!c)
            return nullptr;
    }
    return szText;
}

inline int CompareN_1407DFDE0(const char* szLeft, const char* szRight, unsigned long long nCount)
{
    while (nCount)
    {
        int nLeft = (unsigned char)*szLeft++;
        --nCount;
        int nRight = (unsigned char)*szRight++;
        if (!nLeft || nLeft != nRight)
            return nLeft - nRight;
    }
    return 0;
}

// True when the path names a .texture file under one of the HD art folders (and has no '$' in it).
// 0x00000001407DFDE0
bool sub_00000001407DFDE0(Loader_1407DFDE0* pLoader, const char* szPath)
{
    if (FindChar_1407DFDE0(szPath, '$'))
        return false;
    const char* pExtension = nullptr;
    const char* p = szPath;
    bool bSegmentStart = true;
    for (; *p; ++p)
    {
        char c = *p;
        if (c == '/' || c == '\\')
        {
            pExtension = nullptr;
            bSegmentStart = true;
        }
        else if (c == '.' && !bSegmentStart)
            pExtension = p;
        else
            bSegmentStart = false;
    }
    if (CompareN_1407DFDE0(pExtension ? pExtension : p, ".texture", 8) != 0)
        return false;
    for (const char** ppFolder = g_000000014166C598; ppFolder != g_000000014166C598 + 4; ++ppFolder)
    {
        if (CompareN_1407DFDE0(szPath, *ppFolder, strlen(*ppFolder)) == 0)
            return true;
    }
    return false;
}
