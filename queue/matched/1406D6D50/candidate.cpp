// FONT_BuildFontPath (D2WinFont.cpp). Shape from Iblis-Codex's 1.14d body (0x005013A0, credit Codex). In D2R the
// data directory is a literal ("data\local", propagated at link time) and the length is a size_t.
#include "D2Assert.h"

typedef unsigned __int64 size_t;

int sub_00000001400C9B00(char* szBuffer, const char* szFormat, ...);   // 0x00000001400C9B00
int sub_00000001400649E0(char* szBuffer, size_t nBufferSize, const char* szFormat, ...);   // 0x00000001400649E0

extern bool gbKoreanFonts;   // 0x0000000141EF7035
extern const char* const gaFontNames[];   // 0x0000000141659830
extern char gszFontLanguage[];   // 0x0000000141EF7170

// 0x00000001406D6D50
void FONT_BuildFontPath(int nFont, char* pBuffer, size_t nLength)
{
    char szPath[0x104];
    const int nPathLength = sub_00000001400C9B00(szPath, "%s\\%s\\", "data\\local", "font");
    D2_ASSERT(nLength > nPathLength + 20);

    if (!gbKoreanFonts)
        sub_00000001400649E0(pBuffer, nLength, "%s%s%s", szPath, gszFontLanguage, gaFontNames[nFont]);
    else if (nFont == 13)
        sub_00000001400649E0(pBuffer, nLength, "%s%s%s", szPath, "KOR\\", gaFontNames[nFont]);
    else
        sub_00000001400649E0(pBuffer, nLength, "%s%s%s", szPath, gszFontLanguage, gaFontNames[nFont]);
}
