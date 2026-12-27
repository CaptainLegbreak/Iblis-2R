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
struct Value_14060B350
{
    int nKey;                               // 0x00
    struct { int r, g, b, a; } tColor;       // 0x04
};
struct BlzIntHashTable;
Value_14060B350* sub_000000014060B350(BlzIntHashTable* pUnused, const int* pKey);   // 0x000000014060B350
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

struct Unit;
struct UnitHashTable_140067470;
extern UnitHashTable_140067470 g_0000000141DD0310;   // 0x0000000141DD0310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs all four arguments, as the definition has them: this caller passes the table and the bucket
int sub_000000014008DE00(Unit* pItem);   // 0x000000014008DE00

struct ColorF_140C9D6F0
{
    float r, g, b, a;
};
extern const ColorF_140C9D6F0 g_00000001419992C8;   // 0x00000001419992C8
extern const ColorF_140C9D6F0 g_00000001419992D8;   // 0x00000001419992D8

struct Label_140C9D6F0
{
    char unk0x00[0x10];
    int nUnitId;                            // 0x10
    ColorF_140C9D6F0 tBackground;           // 0x14
    char unk0x24[0xAC - 0x24];
    Color_140664130 tText;                  // 0xAC
};

inline Unit* FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DD0310, nUnitId & 0x7F, nUnitId, nUnitType);
}

inline Color_140664130 GetColor(const ColorSet_140664130* pColors, int nColor)
{
    return *(const Color_140664130*)&pColors->aColors[nColor];
}
inline UI* GetUi() { return g_0000000141E076A8; }
inline bool GetBasicColor(int nColor, unsigned char* r, unsigned char* g, unsigned char* b)
{
    bool bResult = false;
    if (nColor >= 0 && nColor < 13)
    {
        if (IsHd())
        {
            const Color_140664130 c = GetColor(GetUi()->pColors, nColor);
            if (r)
                *r = (unsigned char)c.r;
            if (g)
                *g = (unsigned char)c.g;
            if (b)
                *b = (unsigned char)c.b;
        }
        else
        {
            if (r)
                *r = g_0000000141C817C8[nColor].r;
            if (g)
                *g = g_0000000141C817C8[nColor].g;
            if (b)
                *b = g_0000000141C817C8[nColor].b;
        }
        bResult = true;
    }
    return bResult;
}
inline Color_140664130 GetGemColor(const int& nColor)
{
    return *(const Color_140664130*)&sub_000000014060B350(nullptr, &nColor)->tColor;
}
inline Color_140664130 GetRuneColor(const int& nColor)
{
    return *(const Color_140664130*)&sub_00000001405F1F50(nullptr, &nColor)->tColor;
}
inline Color_140664130 GetTextColor(int nColor, int nAlpha)
{
    unsigned char r = 0, g = 0, b = 0;
    int nKey = 0;   // one key for both tables, as they share its stack slot
    if (nColor < 13)
    {
        GetBasicColor(nColor, &r, &g, &b);
    }
    else if (nColor >= 13 && nColor < 30)
    {
        const Color_140664130 c = GetGemColor(nKey = nColor);
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    else if (nColor >= 30 && nColor < 39)
    {
        const Color_140664130 c = GetRuneColor(nKey = nColor);
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    unsigned char a;
    switch (nAlpha)
    {
    case 0: a = 0x3F; break;
    case 1: a = 0x7F; break;
    case 2: a = 0xBF; break;
    case 5: a = 0xFF; break;
    default: a = 0xFF; break;
    }
    const Color_140664130 tResult = { r, g, b, a };
    return tResult;
}

// Colours the label of an item on the ground: the text goes by the item, and a hovered label gets the other background.
// 0x0000000140C9D6F0
void sub_0000000140C9D6F0(void* pUnused, Label_140C9D6F0* pLabel, int nState)
{
    Unit* pItem = FindUnit(pLabel->nUnitId, 4);
    switch (nState)
    {
    case 1:
        pLabel->tBackground = g_00000001419992D8;
        break;
    default:
        pLabel->tBackground = g_00000001419992C8;
        pLabel->tText = GetTextColor(sub_000000014008DE00(pItem), 5);
        break;
    }
}
