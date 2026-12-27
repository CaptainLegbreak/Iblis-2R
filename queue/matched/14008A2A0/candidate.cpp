#include <string.h>

// The style a text is drawn with: colors, scale, alignment, margins and shadow. A new style starts from the plain
// defaults and then takes the values of the game's default style.
struct TextColor_14008A2A0
{
    int nRed;                               // 0x00
    int nGreen;                             // 0x04
    int nBlue;                              // 0x08
    int nAlpha;                             // 0x0C

    TextColor_14008A2A0() : nRed(0), nGreen(0), nBlue(0), nAlpha(0) {}
    TextColor_14008A2A0(int r, int g, int b, int a) : nRed(r), nGreen(g), nBlue(b), nAlpha(a) {}
};

struct TextPoint_14008A2A0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    TextPoint_14008A2A0() : nX(0), nY(0) {}
};

struct TextScale_14008A2A0
{
    float flX = 1.0f;                       // 0x00
    float flY = 1.0f;                       // 0x04
};

struct TextLayout_14008A2A0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    bool b0C;                               // 0x0C
    bool b0D;                               // 0x0D
    bool b0E;                               // 0x0E
    int n10;                                // 0x10
    bool b14;                               // 0x14

    TextLayout_14008A2A0() : n00(0), n04(0), n08(-1), b0C(false), b0D(true), b0E(false), n10(0), b14(false) {}
};

struct TextShadow_14008A2A0
{
    int n00;                                // 0x00
    TextColor_14008A2A0 tFirst;             // 0x04
    TextColor_14008A2A0 tSecond;            // 0x14
    int n24;                                // 0x24

    TextShadow_14008A2A0() : n00(0), tFirst(0, 0, 200, 0), tSecond(0, 0, 255, 0), n24(0) {}
};

struct TextBlock_14008A2A0
{
    int nData[4];
};

struct TextFace_14008A2A0
{
    int n00;                                // 0x00
    int nSize;                              // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    TextPoint_14008A2A0 tOffset;            // 0x28
    TextScale_14008A2A0 tScale;             // 0x30
    TextLayout_14008A2A0 tLayout;           // 0x38
    int n50;                                // 0x50
    int n54;                                // 0x54
    TextBlock_14008A2A0 t58[2];             // 0x58

    TextFace_14008A2A0()
    {
        n00 = 0;
        nSize = 12;
        n08 = 255;
        n0C = 255;
        n10 = 255;
        n14 = 255;
        n18 = 255;
        n1C = 255;
        n20 = 255;
        n24 = 255;
        tOffset.nX = 0;
        memset(t58, 0, sizeof(t58));
        n50 = 0;
        n54 = 0;
    }
};

struct TextFont_14008A2A0 : TextFace_14008A2A0
{
    TextShadow_14008A2A0 tShadow;           // 0x78
};

struct __declspec(align(16)) Style_14008A2A0
{
    TextFont_14008A2A0 tFont;               // 0x000
    int nA0 = 0;                            // 0x0A0
    int nA4 = 1;                            // 0x0A4
    int nA8 = 2;                            // 0x0A8
    int nAC = 8;                            // 0x0AC
    TextColor_14008A2A0 tB0;                // 0x0B0
    TextColor_14008A2A0 tC0;                // 0x0C0
    bool bD0;                               // 0x0D0
    bool bD1;                               // 0x0D1
    int nD4;                                // 0x0D4
    TextBlock_14008A2A0 tD8;                // 0x0D8
    TextBlock_14008A2A0 tE8;                // 0x0E8
    TextBlock_14008A2A0 tF8;                // 0x0F8
    TextBlock_14008A2A0 t108;               // 0x108
    TextBlock_14008A2A0 t118;               // 0x118
    TextBlock_14008A2A0 t128;               // 0x128
    bool b138 = true;                       // 0x138
    int n13C[2] = {};                       // 0x13C
    bool b144;                              // 0x144

    Style_14008A2A0();
};

extern Style_14008A2A0 g_00000001419991D0;   // 0x00000001419991D0
// iblis: differs the default style is the whole object that this constructor fills
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

inline bool IsHandheld()
{
    return false;
}

inline bool IsGamepadMode()
{
    return IsHandheld() || g_0000000141DCF25F != 0;
}

// 0x000000014008A2A0
Style_14008A2A0::Style_14008A2A0()
{
    tFont = g_00000001419991D0.tFont;
    tB0 = g_00000001419991D0.tB0;
    tC0 = g_00000001419991D0.tC0;
    bD0 = g_00000001419991D0.bD0;
    bD1 = g_00000001419991D0.bD1;
    nD4 = g_00000001419991D0.nD4;
    tD8 = g_00000001419991D0.tD8;
    tE8 = g_00000001419991D0.tE8;
    tF8 = g_00000001419991D0.tF8;
    t108 = g_00000001419991D0.t108;
    t118 = g_00000001419991D0.t118;
    const TextBlock_14008A2A0 tLast = g_00000001419991D0.t128;
    b144 = IsGamepadMode();
    t128 = tLast;
}
