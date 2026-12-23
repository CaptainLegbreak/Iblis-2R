// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
 __declspec(noinline) D2UIPointStrc sub_00000001401891A0()const;
};
struct sub_0000000140189160_Node {char unk0x00[0x30];sub_0000000140189160_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140189160(sub_0000000140189160_Node* p); // 0x0000000140189160
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140189160
static float sub_0000000140189160(sub_0000000140189160_Node* p){return (p->pParent?sub_0000000140189160(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_1401891A0(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
// 0x00000001401891A0
D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0()const {auto p=this;float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}

// Pushes the widget's position and scaled size to 0x00000001405EA2C0, refreshes every visible child through its
// vtable slot 3, then tail-calls 0x00000001405EA420.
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

Point* PositionPhysical_140D096B0(Widget*, Point*); // 0x140667CC0
// iblis: differs the same widget, under the type the rest of this unit uses
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600

struct Rect4
{
    int nX, nY, nWidth, nHeight;
    Rect4(int x, int y, int w, int h) : nX(x), nY(y), nWidth(w), nHeight(h) {}
    bool Contains(const Point& p) const { return p.x >= nX && p.y >= nY && p.x < nX + nWidth && p.y < nY + nHeight; }
};

// Whether a point is in a widget's rectangle on the screen.
__forceinline bool IsInside(Widget* pWidget, const Point& tPoint)
{
    Point tFirst;
    Point tPos = *PositionPhysical_140D096B0(pWidget, &tFirst);
    D2UIPointStrc tSize;
    tSize = ((const D2UIWidgetStrc*)pWidget)->sub_00000001401891A0();
    const Rect4 a(tPos.x, tPos.y, tSize.nX, tSize.nY);
    const Rect4 b = a;
    return b.Contains(tPoint);
}

// Whether a point is on the panel: in its rectangle and, when it has both a container and a title image, on one of them.
// 0x00000001406AC710
bool sub_00000001406AC710(Widget* pWidget, Point tPoint)
{
    if (!IsInside(pWidget, tPoint))
        return false;
    Widget* pContainer = UI_FindDescendantByName(pWidget, "Container");
    Widget* pTitle = UI_FindDescendantByName(pWidget, "TitleImage");
    if (!pContainer || !pTitle)
        return true;
    return IsInside(pContainer, tPoint) || IsInside(pTitle, tPoint);
}
