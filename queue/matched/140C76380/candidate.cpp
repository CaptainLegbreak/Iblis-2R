#include <string.h>
template<class T> __forceinline void* KnownPtr(T* p) { return (void*)p; }
template<class T> __forceinline void* KnownPtr(T& r) { return (void*)&r; }
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14008A2A0
{
namespace {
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

}
struct __declspec(align(16)) DefaultStyle_140C76380 { char a[0x150]; };
extern DefaultStyle_140C76380 g_00000001419991D0;   // 0x00000001419991D0
// iblis: differs the type has no linkage here, so the variable gets a name of its own for it
namespace {
inline const Style_14008A2A0& DefaultStyle() { return reinterpret_cast<const Style_14008A2A0&>(g_00000001419991D0); }
}
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
namespace {

inline bool IsHandheld()
{
    return false;
}

inline bool IsGamepadMode()
{
    return IsHandheld() || g_0000000141DCF25F != 0;
}

// 0x000000014008A2A0
__declspec(noinline) Style_14008A2A0::Style_14008A2A0()
{
    tFont = DefaultStyle().tFont;
    tB0 = DefaultStyle().tB0;
    tC0 = DefaultStyle().tC0;
    bD0 = DefaultStyle().bD0;
    bD1 = DefaultStyle().bD1;
    nD4 = DefaultStyle().nD4;
    tD8 = DefaultStyle().tD8;
    tE8 = DefaultStyle().tE8;
    tF8 = DefaultStyle().tF8;
    t108 = DefaultStyle().t108;
    t118 = DefaultStyle().t118;
    const TextBlock_14008A2A0 tLast = DefaultStyle().t128;
    b144 = IsGamepadMode();
    t128 = tLast;
}
}
}
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 __declspec(noinline) D2UIPointStrc sub_0000000140154A90()const;
};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140154A50
static float sub_0000000140154A50(sub_0000000140154A50_Node* p){return (p->pParent?sub_0000000140154A50(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_140154A90(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
// 0x0000000140154A90
D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90()const {auto p=this;float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}

extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct Point { int x, y; };
struct Widget;
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
struct Rect_140603F60 { int nX, nY, nWidth, nHeight; };
Widget* sub_00000001401A0FC0();   // 0x00000001401A0FC0
void sub_000000014060A1C0(Widget* pTooltip, const char* szName, Rect_140603F60 tRect, void* pText, const char* szExtra);   // 0x000000014060A1C0
struct TipWidget_140603F60;
void sub_0000000140603F60(TipWidget_140603F60* pWidget);   // 0x0000000140603F60

struct Hover_140C76380
{
    char pad000[0x178];
    void* pFocus;                           // 0x178
    char pad180[0x190 - 0x180];
    void* pHover;                           // 0x190
};
struct UI_140C76380
{
    char pad000[0xD0];
    Hover_140C76380* pState;                // 0xD0
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_0000000141547490();   // 0x0000000141547490
extern void* g_00000001419018F8;   // 0x00000001419018F8
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct Object_1406057B0;
void sub_00000001406057B0(Object_1406057B0* pWidget);   // 0x00000001406057B0

// A string with a 16-byte inline buffer.
struct String_140C76380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
extern void* g_000000014252B500;   // 0x000000014252B500
inline String_140C76380& TipText() { return reinterpret_cast<String_140C76380&>(g_000000014252B500); }
struct Initializer_140C76380
{
    Initializer_140C76380()
    {
        TipText().nSize = 0;
        TipText().pData = TipText().aBuffer;
        TipText().aBuffer[0] = 0;
        TipText().nCapacity = 0x800000000000000Full;
        atexit(sub_0000000141547490);
    }
};
struct TipStyle_140C76380
{
    Known_14008A2A0::Style_14008A2A0 tText;  // 0x000
    char pad150[0x110];
};
struct Stock_140C76380
{
    char pad000[0x1D8];
    int nHave;                              // 0x1D8
    int nMost;                              // 0x1DC
    bool bFull;                             // 0x1E0
    char pad1E1[7];
    void* pButton;                          // 0x1E8
};
inline Rect_140603F60 GetScreenRect(void* pWidget)
{
    Point tTemp;
    Point tPos = *PositionPhysical_140C87220(static_cast<Widget_1405F8380*>(pWidget), &tTemp);
    D2UIPointStrc tSize;
    tSize = static_cast<const D2UIWidgetStrc*>(pWidget)->sub_0000000140154A90();
    Rect_140603F60 tRect;
    tRect.nX = tPos.x;
    tRect.nY = tPos.y;
    tRect.nWidth = tSize.nX;
    tRect.nHeight = tSize.nY;
    return tRect;
}

// Shows how many of a stock there are, and how many there can be, while the pointer is over the button.
// 0x0000000140C76380
void sub_0000000140C76380(Stock_140C76380* pWidget)
{
    if (((UI_140C76380*)g_0000000141E076A8)->pState->pFocus == pWidget->pButton)
    {
        static Initializer_140C76380 s_tInit;
        const char* szFormat = static_cast<const char*>(sub_0000000140477C70(0x1044, g_00000001419018F8));
        sub_0000000140084AD0(&g_000000014252B500, szFormat, pWidget->nHave, pWidget->nMost);
        const int nColor = pWidget->bFull ? 3 : 0;
        TipStyle_140C76380 tStyle;
        tStyle.tText.nA0 = nColor;
        const Rect_140603F60 tRect = GetScreenRect(pWidget);
        const char* szText = TipText().pData;
        if (strlen(szText))
        {
            Widget* pTooltip = sub_00000001401A0FC0();
            if (pTooltip)
                sub_000000014060A1C0(pTooltip, szText, tRect, &tStyle, "");
        }
    }
    sub_00000001406057B0(reinterpret_cast<Object_1406057B0*>(pWidget));
}
