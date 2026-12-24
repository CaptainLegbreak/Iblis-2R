struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x48];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

// The node's own scale times those of its parents.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

inline float GetScale_140163EA0(UI* pNode)
{
    if (pNode)
        return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}
inline bool SpriteMode_140163EA0()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

struct Rect_140163EA0
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;

    Rect_140163EA0() {}
};
void sub_0000000140163F80(Rect_140163EA0* pRect);   // 0x0000000140163F80
struct Color_140605C10;
__declspec(noalias) void sub_00000001404B8E00(int nX, int nY, int nWidth, int nHeight, const Color_140605C10* pColor);   // 0x00000001404B8E00
struct Text_140163EA0
{
    char unk0x00[0x80];
    char aStyle[1];                         // 0x80
};
struct Rect_1405EBD00;
void sub_0000000140660170(const char* pText, const Rect_1405EBD00& tRect, void* pStyle, float fScale);   // 0x0000000140660170

// Draws a text on a filled box of the color.
// 0x0000000140163EA0
void sub_0000000140163EA0(const Rect_140163EA0* pRect, Text_140163EA0* pText, const Color_140605C10* pColor)
{
    Rect_140163EA0 tRect;
    tRect = *pRect;
    sub_0000000140163F80(&tRect);
    sub_00000001404B8E00(tRect.nX, tRect.nY, tRect.nX + tRect.nWidth, tRect.nY + tRect.nHeight, pColor);
    if (!SpriteMode_140163EA0())
        tRect.nY -= 2;
    sub_0000000140660170(reinterpret_cast<const char*>(pText), reinterpret_cast<const Rect_1405EBD00&>(tRect), pText->aStyle, GetScale_140163EA0(g_0000000141E076A8));
}
