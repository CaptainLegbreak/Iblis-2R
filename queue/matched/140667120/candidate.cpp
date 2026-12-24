// FONT_BuildFontPath (D2WinFont.cpp). Shape from Iblis-Codex's 1.14d body (0x005013A0, credit Codex). In D2R the
// data directory is a literal ("data\local", propagated at link time) and the length is a size_t.
#include "D2Assert.h"

typedef unsigned __int64 size_t;

int sub_00000001400B2540(char* szBuffer, const char* szFormat, ...);   // 0x00000001400B2540
int sub_000000014005FAE0(char* szBuffer, size_t nBufferSize, const char* szFormat, ...);   // 0x000000014005FAE0

extern bool gbKoreanFonts;   // 0x0000000141E07BCD
extern const char* const gaFontNames[];   // 0x0000000141577A90
extern char gszFontLanguage[];   // 0x0000000141E07F08

// 0x0000000140667120
void FONT_BuildFontPath(int nFont, char* pBuffer, size_t nLength)
{
    char szPath[0x104];
    const int nPathLength = sub_00000001400B2540(szPath, "%s\\%s\\", "data\\local", "font");
    D2_ASSERT(nLength > nPathLength + 20);

    if (!gbKoreanFonts)
        sub_000000014005FAE0(pBuffer, nLength, "%s%s%s", szPath, gszFontLanguage, gaFontNames[nFont]);
    else if (nFont == 13)
        sub_000000014005FAE0(pBuffer, nLength, "%s%s%s", szPath, "KOR\\", gaFontNames[nFont]);
    else
        sub_000000014005FAE0(pBuffer, nLength, "%s%s%s", szPath, gszFontLanguage, gaFontNames[nFont]);
}
