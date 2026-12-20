#include <algorithm>
#include <cstring>
#include "D2Assert.h"

// SStrCopy(szOut, szText, 256), inlined.
inline void CopyText(char* szOut, const char* szText)
{
    size_t nLength = std::min<size_t>(255, strlen(szText));
    memcpy(szOut, szText, nLength);
    szOut[nLength] = 0;
}

// Copies the text after the '*' (at most 17 characters) or, when there is none, the text before it.
// 0x0000000140239310
int sub_0000000140239310(void* pUnused, const char* szText, char* szOut)
{
    D2_ASSERT(szOut);
    *szOut = 0;

    char szBuffer[256] = {};
    for (unsigned int nStar = 0; szText[nStar]; ++nStar)
    {
        if (szText[nStar] == '*')
        {
            unsigned int i = nStar;
            do
            {
                if (i - nStar > 16 || i >= 255)
                    break;
                szBuffer[i - nStar] = szText[i];
                ++i;
            } while (szText[i]);
            *(szBuffer + i) = 0;
            break;
        }
    }

    if (!szBuffer[0])
    {
        unsigned int i = 0;
        while (szText[i] != '*' && szText[i] && i <= 61)
        {
            szBuffer[i] = szText[i];
            ++i;
        }
        *(szBuffer + i) = 0;
    }

    CopyText(szOut, szBuffer);
    return 0;
}
