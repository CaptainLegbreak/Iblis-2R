extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Handle_1406CEB50;
void sub_00000001405EA580(Handle_1406CEB50* pHandle);   // 0x00000001405EA580

struct GlyphSet_1406D70C0
{
    Handle_1406CEB50* pHandle;              // 0x00
    void* pMemory;                          // 0x08
    char pad10[0x10];
    unsigned int nLastUsed;                 // 0x20  in seconds
    char pad24[4];
};
extern GlyphSet_1406D70C0 g_0000000141E29060[14];   // 0x0000000141E29060
// iblis: differs the 14 glyph sets are typed here to reach their fields; the at-exit destructor only needs their storage

struct CelFile_140CA0D30;
CelFile_140CA0D30* sub_0000000140CA0D30(const char* pName);   // 0x0000000140CA0D30
void FONT_BuildFontPath(int nFont, char* pBuffer, unsigned long long nLength);   // 0x00000001406D6D50
void FONT_BuildFontTablePath(int nFont);   // 0x00000001406D6E30

struct Settings_1406D70C0
{
    char pad00[0xB9];
    bool bNoFonts;                          // 0xB9
};
extern Settings_1406D70C0* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern int g_00000001419F66FC;   // 0x00000001419F66FC
extern unsigned int g_0000000141F6F2DC;   // 0x0000000141F6F2DC
extern bool g_0000000141EF7035;   // 0x0000000141EF7035
extern void (*g_0000000141EF7168)();   // 0x0000000141EF7168
void sub_00000001406D7240();   // 0x00000001406D7240
void sub_00000001406D72E0();   // 0x00000001406D72E0

// Selects the current font and returns the previous one: loads its glyph set on first use, stamps it, and every
// ten minutes frees the glyph sets unused for four minutes.
// 0x00000001406D70C0
int sub_00000001406D70C0(int nFont, void* pUnused2, void* pUnused3, void* pUnused4)
{
    int nOld = g_00000001419F66FC;
    unsigned int nNow = GetTickCount() / 1000;
    if (nOld == nFont)
    {
        g_0000000141E29060[nFont].nLastUsed = nNow;
        return nOld;
    }
    g_00000001419F66FC = nFont;
    if (!g_0000000141E29060[nFont].pHandle)
    {
        bool bSkip = g_0000000141EF6910 ? g_0000000141EF6910->bNoFonts : g_0000000141EDE590 > 0.0f;
        if (!bSkip)
        {
            char szPath[0x50];
            FONT_BuildFontPath(nFont, szPath, sizeof(szPath));
            g_0000000141E29060[nFont].pHandle = (Handle_1406CEB50*)sub_0000000140CA0D30(szPath);
            FONT_BuildFontTablePath(nFont);
            g_0000000141E29060[nFont].nLastUsed = nNow;
        }
    }
    if (nNow - g_0000000141F6F2DC > 600)
    {
        g_0000000141F6F2DC = nNow;
        long long i = 0;
        for (GlyphSet_1406D70C0& tSet : g_0000000141E29060)
        {
            if (i != nFont && nNow - tSet.nLastUsed > 240 && tSet.pHandle)
            {
                sub_00000001405EA580(tSet.pHandle);
                tSet.pHandle = nullptr;
            }
            ++i;
        }
    }
    if (g_0000000141EF7035)
        g_0000000141EF7168 = nFont == 13 ? sub_00000001406D72E0 : sub_00000001406D7240;
    return nOld;
}
