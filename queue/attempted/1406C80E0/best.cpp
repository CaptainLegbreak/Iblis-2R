#include <new>
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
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
__declspec(noinline) D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0()const {auto p=this;float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}
}

D2UIPointStrc* PositionPhysical_140D096B0(const D2UIWidgetStrc* pWidget, D2UIPointStrc* pOut);   // 0x0000000140667CC0

struct Panel_1406C80E0
{
    char pad000[0x5C8];
    D2UIWidgetStrc tChild;                  // 0x5C8
};

static __forceinline int Min(int a, int b) { return a < b ? a : b; }
static __forceinline int MaxG(int a, int b) { return b >= a ? b : a; }
static __forceinline const int& MinR(const int& a, const int& b) { return a < b ? a : b; }
static __forceinline const int& MaxR(const int& a, const int& b) { return b < a ? a : b; }
static __forceinline const int& MaxS(const int& a, const int& b) { return a < b ? b : a; }
static __forceinline int MinB(int a, int b) { return b < a ? b : a; }
struct Rc { D2UIPointStrc p; D2UIPointStrc s; int L() const { return p.nX; } int T() const { return p.nY; } int Ri() const { return p.nX + s.nX; } int Bo() const { return p.nY + s.nY; } };
inline Rc PhysRect(const D2UIWidgetStrc* w) { D2UIPointStrc t; Rc r; r.p = *PositionPhysical_140D096B0(w, &t); r.s = w->sub_00000001401891A0(); return r; }
inline void Join(D2UIRectStrc* pOut, const Rc& a, const Rc& b)
{
    int l = MinB(a.p.nX, b.p.nX);
    int t = MinB(a.p.nY, b.p.nY);
    int r = MaxG(a.p.nX + a.s.nX, b.p.nX + b.s.nX);
    int m = MaxG(a.p.nY + a.s.nY, b.p.nY + b.s.nY);
    new (pOut) D2UIRectStrc(l, t, r - l, m - t);
}
// The rectangle on the screen that holds both the panel and its child at 0x5C8.
// 0x00000001406C80E0
D2UIRectStrc* sub_00000001406C80E0(Panel_1406C80E0* pPanel, D2UIRectStrc* pOut)
{
    Rc a = PhysRect(&pPanel->tChild);
    Rc b = PhysRect(reinterpret_cast<D2UIWidgetStrc*>(pPanel));
    Join(pOut, a, b);
    return pOut;
}
