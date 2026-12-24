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

struct Point { int x, y; };
struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void update();
    unsigned char pad[73];
    bool visible;
    Widget** begin;
    unsigned long long count;
};

struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
struct Rect_1405EBD00
{
    Rect_1405EBD00(int a, int b, int c, int d) : nX(a), nY(b), nWidth(c), nHeight(d) {}
    int nX;                                     // 0x00
    int nY;                                     // 0x04
    int nWidth;                                 // 0x08
    int nHeight;                                // 0x0C
};
struct UI
{
    char aUnknown00[0x30];
    sub_0000000140154A50_Node* pParent;         // 0x30
    char aUnknown38[0x80 - 0x38];
    float fScale;                               // 0x80
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_0000000140660170(const char* szText, const Rect_1405EBD00& tRect, void* pStyle, float fScale);   // 0x0000000140660170

inline float GetScale_1405EBD00()
{
    UI* pUI = g_0000000141E076A8;
    if (pUI)
        return (pUI->pParent ? sub_0000000140154A50(pUI->pParent) : 1.0f) * pUI->fScale;
    return 1.0f;
}

// Draws the widget's text in its rectangle on the screen, then updates every visible child.
// 0x00000001405EBD00
void sub_00000001405EBD00(Widget* pWidget)
{
    {
        const float fScale = GetScale_1405EBD00();
        Point tFirst;
        Point tPos = *PositionPhysical_140C87220((Widget_1405F8380*)pWidget, &tFirst);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)pWidget)->sub_0000000140154A90();
        sub_0000000140660170(*(const char**)((char*)pWidget + 0x168), Rect_1405EBD00(tPos.x, tPos.y, tSize.nX, tSize.nY), (char*)pWidget + 0x190, fScale);
    }
    if (pWidget->visible)
    {
        Widget** ppEnd = pWidget->begin + pWidget->count;
        for (Widget** ppChild = pWidget->begin; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->visible)
                (*ppChild)->update();
        }
    }
}
