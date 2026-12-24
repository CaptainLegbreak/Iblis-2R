#include <climits>
#include <cstring>

struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x80 - 0x38];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                      // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

// The scale of a widget with its parents' scales. In this unit as the link knew which registers it leaves alone.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(UI* p)
{
    return (p->pParent ? sub_0000000140154A50(p->pParent) : 1.0f) * p->fScale;
}
__forceinline float GetScale(const UI* p)
{
    if (p)
    {
        return (p->pParent ? sub_0000000140154A50(p->pParent) : 1.0f) * p->fScale;
    }
    return 1.0f;
}

struct FontStyle;
extern FontStyle g_0000000141999DD0;   // 0x0000000141999DD0
extern unsigned g_0000000141999E08;   // 0x0000000141999E08
extern unsigned g_0000000141999E0C;   // 0x0000000141999E0C
extern unsigned g_0000000141999E10;   // 0x0000000141999E10
extern unsigned g_0000000141999E18;   // 0x0000000141999E18
struct Point
{
    int x, y;
};
void sub_0000000140664260(const char*, FontStyle*, Point*, float, const Point*);   // 0x0000000140664260
// iblis: differs the text, style, size and limits as the width helper 0x14065FCA0 passes them; the definition names them as a font and a glyph
unsigned long long sub_0000000140667790(const char*, unsigned long long, int);   // 0x0000000140667790

inline bool Enabled()
{
    UI* pUI = g_0000000141E076A8;
    if (pUI)
        return pUI->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// The text's width, as 0x14065FCA0.
__forceinline int GetTextWidth(const char* pText, FontStyle* pStyle, float fScale)
{
    if (Enabled())
    {
        if (!pStyle)
        {
            g_0000000141999E0C = 0;
            g_0000000141999E10 = ~0u;
            pStyle = &g_0000000141999DD0;
            g_0000000141999E18 = 0;
            g_0000000141999E08 = 0;
        }
        Point tLimits{INT_MAX, INT_MAX};
        Point tResult;
        sub_0000000140664260(pText, pStyle, &tResult, fScale, &tLimits);
        return tResult.x;
    }
    return static_cast<int>(sub_0000000140667790(pText, std::strlen(pText), 0));
}

struct Line_1401147D0
{
    const char* pText;                      // 0x00
    Line_1401147D0* pNext;                  // 0x08
};
struct Popup_1401147D0
{
    Line_1401147D0* pFirst;                 // 0x00
    unsigned short nLines;                  // 0x08
    char unk0x0A[2];
    unsigned short nWidth;                       // 0x0C
    unsigned short nHeight;                      // 0x0E
};

#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Sizes a popup for its lines of text: the widest line and a margin, 15 pixels a line and a margin.
// 0x00000001401147D0
void sub_00000001401147D0(Popup_1401147D0* pPopup)
{
    int nWidth = 0;
    for (Line_1401147D0* pLine = pPopup->pFirst; pLine; pLine = pLine->pNext)
        nWidth = MAX(nWidth, GetTextWidth(pLine->pText, nullptr, GetScale(g_0000000141E076A8)));
    pPopup->nWidth = nWidth + 20;
    pPopup->nHeight = pPopup->nLines * 15 + 6;
}
