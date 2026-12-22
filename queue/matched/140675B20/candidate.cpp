// Builds a text style from a template: every field starts at its default, the template's first 0xA0 bytes are
// copied over them, and unless the font is 14 the font is looked up and an unset size or colour comes from the
// global default style.
int sub_00000001406CEC80(int nMode);   // 0x00000001406CEC80
// iblis: differs its result is used here; the other unit only calls it

struct Layout_140675B20
{
    int n2C = 0;                            // 0x2C
    float f30 = 1.0f;                       // 0x30
    float f34 = 1.0f;                       // 0x34
    int n38 = 0;                            // 0x38
    int n3C = 0;                            // 0x3C
    int n40 = -1;                           // 0x40
    unsigned char b44 = 0;                  // 0x44
    unsigned char b45 = 1;                  // 0x45
    unsigned char b46 = 0;                  // 0x46
    int n48 = 0;                            // 0x48
    unsigned char b4C = 0;                  // 0x4C
};
struct TextLook_140675B20
{
    int nColor;                             // 0x00
    int nSize;                              // 0x04
    int a08[7];                             // 0x08
    int n24;                                // 0x24
    int n28;                                // 0x28
    Layout_140675B20 tLayout;               // 0x2C
    void* p50;                              // 0x50

    TextLook_140675B20()
    {
        nColor = 0;
        nSize = 0xC;
        for (int i = 0; i < 7; ++i)
            a08[i] = 0xFF;
        n24 = 0xFF;
        n28 = 0;
    }
};
struct Quad_140675B20
{
    void* a[4] = {};
};
struct FontStyle : TextLook_140675B20, Quad_140675B20
{
    void* p78;                              // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    int n90;                                // 0x90
    int n94;                                // 0x94
    int n98;                                // 0x98
    int n9C;                                // 0x9C

    FontStyle()
    {
        p50 = nullptr;
        p78 = nullptr;
        n80 = 0;
        n84 = 200;
        n88 = 0;
        n8C = 0;
        n90 = 0;
        n94 = 0xFF;
        n98 = 0;
        n9C = 0;
    }
};
struct Style_140675B20 : FontStyle
{
    int nFont = 14;                         // 0xA0

    Style_140675B20(int nFontMode, const FontStyle& tTemplate);
};
extern FontStyle g_0000000141A88FD0;   // 0x0000000141A88FD0

// 0x0000000140675B20
Style_140675B20::Style_140675B20(int nFontMode, const FontStyle& tTemplate)
{
    *static_cast<FontStyle*>(this) = tTemplate;
    if (nFontMode != 14)
    {
        nFont = sub_00000001406CEC80(nFontMode);
        if (nSize == 0xC)
            nSize = g_0000000141A88FD0.nSize;
        if (nColor == 0)
            nColor = g_0000000141A88FD0.nColor;
    }
}
