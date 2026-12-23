// 0x00000001406D3D60  the RGBA of a text colour index (HD or SD palette, or the two extended colour tables) at one of
// four alpha levels
struct ColorSet_1406D3D60
{
    char pad000[0x188];
    struct { int r, g, b, a; } aColors[13];  // 0x188
};
struct UI {char unknown00[0xB8];bool pending,bEnabled;char padBA[0xC8 - 0xBA];ColorSet_1406D3D60* pColors;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

struct Rgb_1406D3D60
{
    unsigned char r, g, b;
};
extern const Rgb_1406D3D60 g_0000000141D709D8[13];   // 0x0000000141D709D8

struct Value_140661910
{
    int nKey;                               // 0x00
    struct { int r, g, b, a; } tColor;       // 0x04
};
struct BlzIntHashTable;
Value_140661910* sub_000000014067ACF0(BlzIntHashTable* pUnused, const int* pKey);   // 0x000000014067ACF0
Value_140661910* sub_0000000140661910(BlzIntHashTable* pUnused, const int* pKey);   // 0x0000000140661910

struct Color_1406D3D60
{
    int r, g, b, a;
};

inline bool IsHd()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// 0x00000001406D3D60
Color_1406D3D60 sub_00000001406D3D60(int nColor, int nAlpha)
{
    unsigned char g = 0, r = 0, b = 0;
    if (nColor < 13)
    {
        if ((unsigned int)nColor <= 12)
        {
            const bool bHd = IsHd();
            const long long i = nColor;
            if (bHd)
            {
                auto c = g_0000000141EF6910->pColors->aColors[i];
                r = (unsigned char)c.r;
                g = (unsigned char)c.g;
                b = (unsigned char)c.b;
            }
            else
            {
                r = g_0000000141D709D8[i].r;
                g = g_0000000141D709D8[i].g;
                b = g_0000000141D709D8[i].b;
            }
        }
    }
    else if (nColor < 30)
    {
        int nKey = nColor;
        auto c = sub_000000014067ACF0(nullptr, &nKey)->tColor;
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    else if (nColor < 39)
    {
        int nKey = nColor;
        auto c = sub_0000000140661910(nullptr, &nKey)->tColor;
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    int a;
    switch (nAlpha)
    {
    case 0: a = 0x3F; break;
    case 1: a = 0x7F; break;
    case 2: a = 0xBF; break;
    case 3: a = 0xFF; break;
    default: a = 0xFF; break;
    }
    Color_1406D3D60 tResult;
    tResult.r = r;
    tResult.g = g;
    tResult.b = b;
    tResult.a = a;
    return tResult;
}
