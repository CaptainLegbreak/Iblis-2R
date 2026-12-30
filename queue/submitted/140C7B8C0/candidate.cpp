// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 __declspec(noinline) __declspec(noalias)
 D2UIPointStrc sub_0000000140154A90()const;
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

struct Point;
struct Widget;
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) void sub_00000001405F84D0(Widget* pWidget, Point* pPosition);   // 0x00000001405F84D0
// iblis: differs the same widget under the type this unit uses
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) D2UIRectStrc sub_00000001405E65F0(float fScale);   // 0x00000001405E65F0
void sub_0000000140C8D380(Widget* pPanel);   // 0x0000000140C8D380

struct Panel_140C7B8C0
{
    char unk0x000[0x1e0];
    float fScale;                           // 0x1E8
};

__forceinline void SetPosition(Widget* pWidget, const D2UIPointStrc& tPoint) { sub_00000001405F84D0(pWidget, (Point*)&tPoint); }
__forceinline void SetPosition2(Widget* pWidget, D2UIPointStrc tPoint) { sub_00000001405F84D0(pWidget, (Point*)&tPoint); }
__forceinline void SetPosition3(Widget* pWidget, int nX, int nY) { D2UIPointStrc tPoint(nX, nY); sub_00000001405F84D0(pWidget, (Point*)&tPoint); }
__forceinline void SetPosition4(Widget* pWidget, int nX, const int& nY) { D2UIPointStrc tPoint; tPoint.nX = nX; tPoint.nY = nY; sub_00000001405F84D0(pWidget, (Point*)&tPoint); }
__forceinline int GetWidth(Widget* p) { const D2UIPointStrc tSize = ((D2UIWidgetStrc*)p)->sub_0000000140154A90(); return tSize.nX; }
__forceinline int GetWidth2(Widget* p) { return ((D2UIWidgetStrc*)p)->sub_0000000140154A90().nX; }

// Puts the panel's four corner pieces at the corners of the scaled safe area.
// 0x0000000140C7B8C0
void sub_0000000140C7B8C0(Panel_140C7B8C0* pPanel)
{
    const D2UIRectStrc tRect = sub_00000001405E65F0(pPanel->fScale);
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "TopLeftCorner"))
    {
        D2UIPointStrc tPoint{ tRect.tPosition.nX, tRect.tPosition.nY };
        sub_00000001405F84D0(pCorner, (Point*)&tPoint);
    }
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "TopRightCorner"))
    {
        const int& nWidth = ((D2UIWidgetStrc*)pCorner)->sub_0000000140154A90().nX;
        D2UIPointStrc tPoint;
        tPoint.nY = tRect.tPosition.nY;
        tPoint.nX = tRect.tSize.nX - nWidth + tRect.tPosition.nX;
        sub_00000001405F84D0(pCorner, (Point*)&tPoint);
    }
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "BottomLeftCorner"))
    {
        D2UIPointStrc tPoint{ tRect.tPosition.nX, tRect.tSize.nY - ((D2UIWidgetStrc*)pCorner)->sub_0000000140154A90().nY + tRect.tPosition.nY };
        sub_00000001405F84D0(pCorner, (Point*)&tPoint);
    }
    if (Widget* pCorner = UI_FindDescendantByName((Widget*)pPanel, "BottomRightCorner"))
    {
        D2UIPointStrc tPoint{ tRect.tSize.nX - ((D2UIWidgetStrc*)pCorner)->sub_0000000140154A90().nX + tRect.tPosition.nX, tRect.tSize.nY - ((D2UIWidgetStrc*)pCorner)->sub_0000000140154A90().nY + tRect.tPosition.nY };
        sub_00000001405F84D0(pCorner, (Point*)&tPoint);
    }
    sub_0000000140C8D380((Widget*)pPanel);
}
