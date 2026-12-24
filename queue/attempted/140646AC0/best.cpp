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
Point* PositionPhysical_140C87220(Widget*, Point*); // 0x1405F8380

inline int Clamp_140646AC0(int nValue, int nLow, int nHigh)
{
    return nValue < nLow ? nLow : (nHigh < nValue ? nHigh : nValue);
}

// A scroll bar: its thumb, and whether it runs across.
struct ScrollBar_140646AC0
{
    char _unk0x000[0x580];
    D2UIWidgetStrc* pThumb;                 // 0x580
    bool bHorizontal;                       // 0x588

    float GetRatio(Point tCursor);
};

// Where the cursor puts the thumb along the bar, from 0 to 1: the thumb centred on the cursor, kept inside the bar.
// 0x0000000140646AC0
float ScrollBar_140646AC0::GetRatio(Point tCursor)
{
    Point tPosition;
    Point tPos = *PositionPhysical_140C87220((Widget*)this, &tPosition);
    D2UIPointStrc tSize;
    tSize = ((const D2UIWidgetStrc*)this)->sub_0000000140154A90();
    D2UIPointStrc tThumb = pThumb->sub_0000000140154A90();
    int nMaxX = tSize.nX + tPos.x - tThumb.nX;
    int nMaxY = tSize.nY + tPos.y - tThumb.nY;
    if (bHorizontal)
    {
        int nX = Clamp_140646AC0(tCursor.x - tThumb.nX / 2, tPos.x, nMaxX);
        return (float)(nX - tPos.x) / (float)(nMaxX - tPos.x);
    }
    int nY = Clamp_140646AC0(tCursor.y - tThumb.nY / 2, tPos.y, nMaxY);
    return (float)(nY - tPos.y) / (float)(nMaxY - tPos.y);
}
