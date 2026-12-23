// iblis: std:c++17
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


struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140D096B0(Widget*, Point*); // 0x140667CC0

inline Point GetPosition_1406B1380(void* p)
{
    Point tTemp;
    return *PositionPhysical_140D096B0((Widget*)p, &tTemp);
}

// A container that can scroll: its children, first to last.
struct Container_1406B1380
{
    char _unk0x000[0x1D0];
    Container_1406B1380** ppChildren;       // 0x1D0
    unsigned long long nChildren;           // 0x1D8

    bool IsClipped(int nSide);
};

// Whether the children reach past the container's top (0), bottom (1), left (2) or right (3) edge.
// 0x00000001406B1380
bool Container_1406B1380::IsClipped(int nSide)
{
    Container_1406B1380** ppList = ppChildren;
    Point tTemp;
    Point tFirst = *PositionPhysical_140D096B0((Widget*)ppList[0], &tTemp);
    Container_1406B1380* o_pLast = ppList[nChildren - 1];
    Container_1406B1380*& pLast = o_pLast;
    Point tLast = *PositionPhysical_140D096B0((Widget*)pLast, &tTemp);
    D2UIPointStrc tLastSize;
    tLastSize = ((const D2UIWidgetStrc*)pLast)->sub_00000001401891A0();
    bool bClipped = false;
    switch (nSide)
    {
    case 0:
    {
        bClipped = tFirst.y > GetPosition_1406B1380(this).y;
        break;
    }
    case 1:
    {
        Point tPos = GetPosition_1406B1380(this);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)this)->sub_00000001401891A0();
        bClipped = tLastSize.nY + tLast.y < tPos.y + tSize.nY;
        break;
    }
    case 2:
        bClipped = tFirst.x > PositionPhysical_140D096B0((Widget*)this, &tTemp)->x;
        break;
    case 3:
    {
        Point tPos = GetPosition_1406B1380(this);
        D2UIPointStrc tSize;
        tSize = ((const D2UIWidgetStrc*)this)->sub_00000001401891A0();
        bClipped = tLastSize.nX + tLast.x < tSize.nX + tPos.x;
        break;
    }
    }
    return bClipped;
}
