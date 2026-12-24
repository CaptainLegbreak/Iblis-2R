extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Handle_14065EFB0;
void sub_000000014057B9E0(Handle_14065EFB0* pHandle);   // 0x000000014057B9E0

struct GlyphSet_140667490
{
    Handle_14065EFB0* pHandle;              // 0x00
    void* pMemory;                          // 0x08
    char pad10[0x10];
    unsigned int nLastUsed;                 // 0x20  in seconds
    char pad24[4];
};
extern GlyphSet_140667490 g_0000000141D39DE0[14];   // 0x0000000141D39DE0
// iblis: differs the 14 glyph sets are typed here to reach their fields; the at-exit destructor only needs their storage

struct CelFile_140C25220;
CelFile_140C25220* sub_0000000140C25220(const char* pName);   // 0x0000000140C25220
void FONT_BuildFontPath(int nFont, char* pBuffer, unsigned long long nLength);   // 0x0000000140667120
void FONT_BuildFontTablePath(int nFont);   // 0x0000000140667200

struct Settings_140667490
{
    char pad00[0xB9];
    bool bNoFonts;                          // 0xB9
};
extern Settings_140667490* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_0000000141ACC148;   // 0x0000000141ACC148
extern unsigned int g_0000000141E8002C;   // 0x0000000141E8002C
extern bool g_0000000141E07BCD;   // 0x0000000141E07BCD
extern void (*g_0000000141E07F00)();   // 0x0000000141E07F00
void sub_0000000140667610();   // 0x0000000140667610
void sub_00000001406676B0();   // 0x00000001406676B0

// Selects the current font and returns the previous one: loads its glyph set on first use, stamps it, and every
// ten minutes frees the glyph sets unused for four minutes.
// 0x0000000140667490
int sub_0000000140667490(int nFont, void* pUnused2, void* pUnused3, void* pUnused4)
{
    int nOld = g_0000000141ACC148;
    unsigned int nNow = GetTickCount() / 1000;
    if (nOld == nFont)
    {
        g_0000000141D39DE0[nFont].nLastUsed = nNow;
        return nOld;
    }
    g_0000000141ACC148 = nFont;
    if (!g_0000000141D39DE0[nFont].pHandle)
    {
        bool bSkip = g_0000000141E076A8 ? g_0000000141E076A8->bNoFonts : g_0000000141DEF328 > 0.0f;
        if (!bSkip)
        {
            char szPath[0x50];
            FONT_BuildFontPath(nFont, szPath, sizeof(szPath));
            g_0000000141D39DE0[nFont].pHandle = (Handle_14065EFB0*)sub_0000000140C25220(szPath);
            FONT_BuildFontTablePath(nFont);
            g_0000000141D39DE0[nFont].nLastUsed = nNow;
        }
    }
    if (nNow - g_0000000141E8002C > 600)
    {
        g_0000000141E8002C = nNow;
        long long i = 0;
        for (GlyphSet_140667490& tSet : g_0000000141D39DE0)
        {
            if (i != nFont && nNow - tSet.nLastUsed > 240 && tSet.pHandle)
            {
                sub_000000014057B9E0(tSet.pHandle);
                tSet.pHandle = nullptr;
            }
            ++i;
        }
    }
    if (g_0000000141E07BCD)
        g_0000000141E07F00 = nFont == 13 ? sub_00000001406676B0 : sub_0000000140667610;
    return nOld;
}
