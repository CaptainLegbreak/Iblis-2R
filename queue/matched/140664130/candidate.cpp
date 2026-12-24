// 0x0000000140664130  the RGBA of a text colour index (HD or SD palette, or the two extended colour tables) at one of
// four alpha levels
struct ColorSet_140664130
{
    char pad000[0x188];
    struct { int r, g, b, a; } aColors[13];  // 0x188
};
struct UI {char unknown00[0xB8];bool pending,bEnabled;char padBA[0xC8 - 0xBA];ColorSet_140664130* pColors;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

struct Rgb_140664130
{
    unsigned char r, g, b;
};
extern const Rgb_140664130 g_0000000141C817C8[13];   // 0x0000000141C817C8

struct Value_1405F1F50
{
    int nKey;                               // 0x00
    struct { int r, g, b, a; } tColor;       // 0x04
};
struct BlzIntHashTable;
Value_1405F1F50* sub_000000014060B350(BlzIntHashTable* pUnused, const int* pKey);   // 0x000000014060B350
Value_1405F1F50* sub_00000001405F1F50(BlzIntHashTable* pUnused, const int* pKey);   // 0x00000001405F1F50

struct Color_140664130
{
    int r, g, b, a;
};

inline bool IsHd()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// 0x0000000140664130
Color_140664130 sub_0000000140664130(int nColor, int nAlpha)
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
                auto c = g_0000000141E076A8->pColors->aColors[i];
                r = (unsigned char)c.r;
                g = (unsigned char)c.g;
                b = (unsigned char)c.b;
            }
            else
            {
                r = g_0000000141C817C8[i].r;
                g = g_0000000141C817C8[i].g;
                b = g_0000000141C817C8[i].b;
            }
        }
    }
    else if (nColor < 30)
    {
        int nKey = nColor;
        auto c = sub_000000014060B350(nullptr, &nKey)->tColor;
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    else if (nColor < 39)
    {
        int nKey = nColor;
        auto c = sub_00000001405F1F50(nullptr, &nKey)->tColor;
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
    Color_140664130 tResult;
    tResult.r = r;
    tResult.g = g;
    tResult.b = b;
    tResult.a = a;
    return tResult;
}
