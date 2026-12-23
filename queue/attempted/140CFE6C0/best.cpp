// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
 __declspec(noinline)
 D2UIPointStrc sub_00000001401891A0()const;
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

struct Point;
struct Widget;
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
__declspec(noalias) void sub_0000000140667E10(Widget* pWidget, Point* pPosition);   // 0x0000000140667E10
__declspec(noalias) D2UIRectStrc sub_0000000140655F20(float fScale);   // 0x0000000140655F20
void sub_0000000140D0FD30(Widget* pPanel);   // 0x0000000140D0FD30

struct Panel_140CFE6C0
{
    char unk0x000[0x1E8];
    float fScale;                           // 0x1E8
};

__forceinline void SetPosition(Widget* pWidget, const D2UIPointStrc& tPoint) { sub_0000000140667E10(pWidget, (Point*)&tPoint); }
__forceinline void SetPosition2(Widget* pWidget, D2UIPointStrc tPoint) { sub_0000000140667E10(pWidget, (Point*)&tPoint); }
__forceinline void SetPosition3(Widget* pWidget, int nX, int nY) { D2UIPointStrc tPoint(nX, nY); sub_0000000140667E10(pWidget, (Point*)&tPoint); }
__forceinline void SetPosition4(Widget* pWidget, int nX, const int& nY) { D2UIPointStrc tPoint; tPoint.nX = nX; tPoint.nY = nY; sub_0000000140667E10(pWidget, (Point*)&tPoint); }
__forceinline int GetWidth(Widget* p) { const D2UIPointStrc tSize = ((D2UIWidgetStrc*)p)->sub_00000001401891A0(); return tSize.nX; }
__forceinline int GetWidth2(Widget* p) { return ((D2UIWidgetStrc*)p)->sub_00000001401891A0().nX; }

// Puts the panel's four corner pieces at the corners of the scaled safe area.
// 0x0000000140CFE6C0
void sub_0000000140CFE6C0(Panel_140CFE6C0* pPanel)
{
    const D2UIRectStrc tRect = sub_0000000140655F20(pPanel->fScale);
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "TopLeftCorner"))
    {
        D2UIPointStrc tPoint{ tRect.tPosition.nX, tRect.tPosition.nY };
        sub_0000000140667E10(pCorner, (Point*)&tPoint);
    }
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "TopRightCorner"))
    {
        D2UIPointStrc tPoint;
        D2UIPointStrc* const pPoint = &tPoint;
        pPoint->nX = tRect.tSize.nX - GetWidth2(pCorner) + tRect.tPosition.nX;
        pPoint->nY = tRect.tPosition.nY;
        sub_0000000140667E10(pCorner, (Point*)pPoint);
    }
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "BottomLeftCorner"))
    {
        D2UIPointStrc tPoint{ tRect.tPosition.nX, tRect.tSize.nY - ((D2UIWidgetStrc*)pCorner)->sub_00000001401891A0().nY + tRect.tPosition.nY };
        sub_0000000140667E10(pCorner, (Point*)&tPoint);
    }
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "BottomRightCorner"))
    {
        D2UIPointStrc tPoint{ tRect.tSize.nX - ((D2UIWidgetStrc*)pCorner)->sub_00000001401891A0().nX + tRect.tPosition.nX, tRect.tSize.nY - ((D2UIWidgetStrc*)pCorner)->sub_00000001401891A0().nY + tRect.tPosition.nY };
        sub_0000000140667E10(pCorner, (Point*)&tPoint);
    }
    sub_0000000140D0FD30((Widget*)pPanel);
}
