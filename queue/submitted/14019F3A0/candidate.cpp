struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

// The node's own scale times those of its parents.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

inline float GetScale_14019F3A0(UI* pNode)
{
    if (pNode)
        return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}
inline bool SpriteMode_14019F3A0()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

struct Rect_14019F3A0
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;

    Rect_14019F3A0() {}
};
void sub_000000014019F480(Rect_14019F3A0* pRect);   // 0x000000014019F480
struct Color_1406754C0;
__declspec(noalias) void sub_00000001405276D0(int nX, int nY, int nWidth, int nHeight, const Color_1406754C0* pColor);   // 0x00000001405276D0
struct Text_14019F3A0
{
    char unk0x00[0x80];
    char aStyle[1];                         // 0x80
};
struct Rect_14065B650;
void sub_00000001406CFD10(const char* pText, const Rect_14065B650& tRect, void* pStyle, float fScale);   // 0x00000001406CFD10

// Draws a text on a filled box of the color.
// 0x000000014019F3A0
void sub_000000014019F3A0(const Rect_14019F3A0* pRect, Text_14019F3A0* pText, const Color_1406754C0* pColor)
{
    Rect_14019F3A0 tRect;
    tRect = *pRect;
    sub_000000014019F480(&tRect);
    sub_00000001405276D0(tRect.nX, tRect.nY, tRect.nX + tRect.nWidth, tRect.nY + tRect.nHeight, pColor);
    if (!SpriteMode_14019F3A0())
        tRect.nY -= 2;
    sub_00000001406CFD10(reinterpret_cast<const char*>(pText), reinterpret_cast<const Rect_14065B650&>(tRect), pText->aStyle, GetScale_14019F3A0(g_0000000141EF6910));
}
