#include <string.h>

// the folders whose textures count as HD art: data/hd/character/, data/hd/objects/, data/hd/items/, data/hd/env/
extern const char* g_00000001417596F0[4];   // 0x00000001417596F0

struct Loader_140850F90;

// The engine's own string helpers (inlined): find a character, and compare at most n characters.
inline const char* FindChar_140850F90(const char* szText, char cWanted)
{
    for (char c = *szText; c != cWanted; c = *++szText)
    {
        if (!c)
            return nullptr;
    }
    return szText;
}

inline int CompareN_140850F90(const char* szLeft, const char* szRight, unsigned long long nCount)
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
// 0x0000000140850F90
bool sub_0000000140850F90(Loader_140850F90* pLoader, const char* szPath)
{
    if (FindChar_140850F90(szPath, '$'))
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
    if (CompareN_140850F90(pExtension ? pExtension : p, ".texture", 8) != 0)
        return false;
    for (const char** ppFolder = g_00000001417596F0; ppFolder != g_00000001417596F0 + 4; ++ppFolder)
    {
        if (CompareN_140850F90(szPath, *ppFolder, strlen(*ppFolder)) == 0)
            return true;
    }
    return false;
}
