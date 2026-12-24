#include <string.h>
#pragma intrinsic(strlen)

struct UI { char prefix[0xB9]; bool textEnabled; };
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
inline bool Enabled() { auto ui = g_0000000141E076A8; if (ui) return ui->textEnabled; return g_0000000141DEF328 > 0.f; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Size_140660030
{
    int nWidth;                                 // 0x00
    int nHeight;                                // 0x04
};
struct TextView_140660170
{
    const char* pText;                          // 0x00
    unsigned long long nLength;                 // 0x08
};

struct Rest_140660030
{
    long long nCapacity;                        // 0x00
    int n18;                                    // 0x08
    Size_140660030 tSize;                       // 0x0C
    int n24;                                    // 0x14
};
struct Layout_140660030
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    Rest_140660030 tRest;                       // 0x10

};

extern Layout_140660030 g_0000000141F752D0;   // 0x0000000141F752D0
extern "C" int atexit(void (*pFunction)());
void sub_000000014152A770();   // 0x000000014152A770
// The shared layout is set up on first use and freed at exit.
struct Init_140660030
{
    Init_140660030()
    {
        g_0000000141F752D0.pData = nullptr; g_0000000141F752D0.nSize = 0; memset(&g_0000000141F752D0.tRest, 0, sizeof(Rest_140660030));
        atexit(sub_000000014152A770);
    }
};

struct Font_140664260;
struct Glyph_140664260;
struct Style_140664260;
void sub_0000000140664260(Font_140664260* pFont, Glyph_140664260* pGlyph, int* pSize, float fScale, const Style_140664260* pStyle);   // 0x0000000140664260
void sub_0000000140667C00(TextView_140660170* pText, void* pOut, Layout_140660030* pLayout, const Style_140664260* pStyle);   // 0x0000000140667C00

struct View : TextView_140660170 { View(const char* s) { pText = s; unsigned long long n = 0; if (*s) n = strlen(s); nLength = n; } };
inline unsigned long long Len(const char* s) { unsigned long long n = 0; if (*s) while (s[n]) ++n; return n; }
// Measures a text: through the new text renderer when it is on, otherwise by laying it out in a shared layout.
// 0x0000000140660030
Size_140660030 sub_0000000140660030(const char* szText, void* pFont, float fScale, const Style_140664260* pStyle)
{
    if (Enabled())
    {
        Size_140660030 tSize;
        sub_0000000140664260((Font_140664260*)szText, (Glyph_140664260*)pFont, &tSize.nWidth, fScale, pStyle);
        return tSize;
    }
    static Init_140660030 s_tInit;
    {
    TextView_140660170 tText; tText.pText = szText;
    unsigned long long n = 0;
    if (*szText) n = strlen(szText);
    tText.nLength = n;
    sub_0000000140667C00(&tText, pFont, &g_0000000141F752D0, pStyle);
    }
    Size_140660030 tSize;
    tSize.nWidth = g_0000000141F752D0.tRest.tSize.nWidth;
    tSize.nHeight = g_0000000141F752D0.tRest.tSize.nHeight;
    return tSize;
}
