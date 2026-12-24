// The screen rectangle of a labelled widget: a widget that shows its text puts the scaled offset on the left and takes
// the text's width as its own.
#include <climits>
#include <cstring>

// The size helper and what it calls stay in this unit with their verified bodies: the link knew which registers they
// leave alone.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 D2UIPointStrc sub_0000000140154A90()const;
};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140154A50
static float sub_0000000140154A50(sub_0000000140154A50_Node* p){return (p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_140154A90(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
__declspec(noinline)
// 0x0000000140154A90
D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90()const {auto p=this;float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}

struct Point
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct Rect
{
    Point tPosition;                        // 0x00
    Point tSize;                            // 0x08

    Rect() = default;
    Rect(Point tP, D2UIPointStrc tS)
    {
        tPosition.x = tP.x; tPosition.y = tP.y; tSize.x = tS.nX; tSize.y = tS.nY;
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a small buffer of its own; a negative capacity marks storage it does not own.
struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    ~String()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct FontStyle
{
    char aData[0xA0];
};

struct UI
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual String GetText() const;         // slot 0xC0
    char unk0x08[0x30 - 0x08];
    UI* pParent;                            // 0x30
    char unk0x38[0x80 - 0x38];
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
    char unk0xBA[0x658 - 0xBA];
    FontStyle tStyle;                       // 0x658
    char unk0x6F8[0x750 - 0x6F8];
    int nTextOffset;                        // 0x750

    Rect sub_0000000140617410() const;
    Point PositionPhysical_140C87220() const;   // 0x00000001405F8380
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

__forceinline float GetWidgetScale(const UI* p)
{
    return (p->pParent ? sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent) : 1.0f) * p->fScale;
}
__forceinline float GetScale(const UI* p)
{
    if (p)
        return GetWidgetScale(p);
    return 1.0f;
}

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
        Point tLimits{INT_MAX, INT_MAX};
        Point tResult;
        sub_0000000140664260(pText, pStyle, &tResult, fScale, &tLimits);
        return tResult.x;
    }
    return static_cast<int>(sub_0000000140667790(pText, std::strlen(pText), 0));
}

// 0x0000000140617410
Rect UI::sub_0000000140617410() const
{
    const UI* const pThis = this;
    Rect tRect{ pThis->PositionPhysical_140C87220(), ((const D2UIWidgetStrc*)pThis)->sub_0000000140154A90() };
    if (!pThis->tStyle.aData[0x44])
    {
        tRect.tPosition.x = tRect.tPosition.x + (int)(GetWidgetScale(pThis) * (float)pThis->nTextOffset);
        FontStyle tStyle = pThis->tStyle;
        const float fScale = GetScale(g_0000000141E076A8);
        tRect.tSize.x = GetTextWidth(pThis->GetText().pData, &tStyle, fScale);
    }
    return tRect;
}
