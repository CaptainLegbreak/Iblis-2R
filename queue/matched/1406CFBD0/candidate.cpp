#include <string.h>
#pragma intrinsic(strlen)

struct UI { char prefix[0xB9]; bool textEnabled; };
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
inline bool Enabled() { auto ui = g_0000000141EF6910; if (ui) return ui->textEnabled; return g_0000000141EDE590 > 0.f; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Size_1406CFBD0
{
    int nWidth;                                 // 0x00
    int nHeight;                                // 0x04
};
struct TextView_1406CFD10
{
    const char* pText;                          // 0x00
    unsigned long long nLength;                 // 0x08
};

struct Rest_1406CFBD0
{
    long long nCapacity;                        // 0x00
    int n18;                                    // 0x08
    Size_1406CFBD0 tSize;                       // 0x0C
    int n24;                                    // 0x14
};
struct Layout_1406CFBD0
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    Rest_1406CFBD0 tRest;                       // 0x10

};

extern Layout_1406CFBD0 g_00000001420648A0;   // 0x00000001420648A0
// iblis: differs the shared text layout itself; other units only take its address
extern "C" int atexit(void (*pFunction)());
void sub_00000001415B8EE0();   // 0x00000001415B8EE0
// The shared layout is set up on first use and freed at exit.
struct Init_1406CFBD0
{
    Init_1406CFBD0()
    {
        g_00000001420648A0.pData = nullptr; g_00000001420648A0.nSize = 0; memset(&g_00000001420648A0.tRest, 0, sizeof(Rest_1406CFBD0));
        atexit(sub_00000001415B8EE0);
    }
};

struct Font_1406D3E90;
struct Glyph_1406D3E90;
struct Style_1406D3E90;
void sub_00000001406D3E90(Font_1406D3E90* pFont, Glyph_1406D3E90* pGlyph, int* pSize, float fScale, const Style_1406D3E90* pStyle);   // 0x00000001406D3E90
void sub_00000001406D7830(TextView_1406CFD10* pText, void* pOut, Layout_1406CFBD0* pLayout, const Style_1406D3E90* pStyle);   // 0x00000001406D7830

struct View : TextView_1406CFD10 { View(const char* s) { pText = s; unsigned long long n = 0; if (*s) n = strlen(s); nLength = n; } };
inline unsigned long long Len(const char* s) { unsigned long long n = 0; if (*s) while (s[n]) ++n; return n; }
// Measures a text: through the new text renderer when it is on, otherwise by laying it out in a shared layout.
// 0x00000001406CFBD0
Size_1406CFBD0 sub_00000001406CFBD0(const char* szText, void* pFont, float fScale, const Style_1406D3E90* pStyle)
{
    if (Enabled())
    {
        Size_1406CFBD0 tSize;
        sub_00000001406D3E90((Font_1406D3E90*)szText, (Glyph_1406D3E90*)pFont, &tSize.nWidth, fScale, pStyle);
        return tSize;
    }
    static Init_1406CFBD0 s_tInit;
    {
    TextView_1406CFD10 tText; tText.pText = szText;
    unsigned long long n = 0;
    if (*szText) n = strlen(szText);
    tText.nLength = n;
    sub_00000001406D7830(&tText, pFont, &g_00000001420648A0, pStyle);
    }
    Size_1406CFBD0 tSize;
    tSize.nWidth = g_00000001420648A0.tRest.tSize.nWidth;
    tSize.nHeight = g_00000001420648A0.tRest.tSize.nHeight;
    return tSize;
}
