// iblis: std:c++17
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
__declspec(noalias) static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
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
__declspec(noinline)
// 0x0000000140154A90
static D2UIPointStrc* sub_0000000140154A90(const D2UIWidgetStrc* p, D2UIPointStrc* pResult) {float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
*pResult = result; return pResult;}
}


struct Point { int x, y; };
struct Widget;
__declspec(noalias) Point* PositionPhysical_140C87220(Widget*, Point*); // 0x1405F8380

inline Point GetPosition_140641BC0(void* p)
{
    Point tTemp;
    return *PositionPhysical_140C87220((Widget*)p, &tTemp);
}

// A container that can scroll: its children, first to last.
struct Container_140641BC0
{
    char _unk0x000[0x1D0];
    Container_140641BC0** ppChildren;       // 0x1D0
    unsigned long long nChildren;           // 0x1D8

    bool IsClipped(int nSide);
};

// Whether the children reach past the container's top (0), bottom (1), left (2) or right (3) edge.
// 0x0000000140641BC0
bool Container_140641BC0::IsClipped(int nSide)
{
    Container_140641BC0** ppList = ppChildren;
    Point tTemp;
    D2UIPointStrc tSizeTemp;
    Point tFirst = *PositionPhysical_140C87220((Widget*)ppList[0], &tTemp);
    Container_140641BC0* pLast = ppList[nChildren - 1];
    Point tLast = *PositionPhysical_140C87220((Widget*)pLast, &tTemp);
    D2UIPointStrc tLastSize = *sub_0000000140154A90((const D2UIWidgetStrc*)pLast, &tSizeTemp);
    bool bClipped = false;
    switch (nSide)
    {
    case 0:
    {
        Point tPos;
        *(unsigned long long*)&tPos = *(const unsigned long long*)PositionPhysical_140C87220((Widget*)this, &tTemp);
        bClipped = tFirst.y > tPos.y;
        break;
    }
    case 1:
    {
        Point tPos;
        *(unsigned long long*)&tPos = *(const unsigned long long*)PositionPhysical_140C87220((Widget*)this, &tTemp);
        D2UIPointStrc tSize;
        tSize = *sub_0000000140154A90((const D2UIWidgetStrc*)this, &tSizeTemp);
        bClipped = tLastSize.nY + tLast.y < tSize.nY + tPos.y;
        break;
    }
    case 2:
        bClipped = tFirst.x > PositionPhysical_140C87220((Widget*)this, &tTemp)->x;
        break;
    case 3:
    {
        Point tPos;
        *(unsigned long long*)&tPos = *(const unsigned long long*)PositionPhysical_140C87220((Widget*)this, &tTemp);
        D2UIPointStrc tSize;
        tSize = *sub_0000000140154A90((const D2UIWidgetStrc*)this, &tSizeTemp);
        bClipped = tLastSize.nX + tLast.x < tSize.nX + tPos.x;
        break;
    }
    }
    return bClipped;
}
