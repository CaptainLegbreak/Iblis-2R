// iblis: fp:fast
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
 __declspec(noinline)
 D2UIPointStrc sub_00000001401891A0()const;
 D2UIPointStrc sub_0000000140667CC0()const; // 0x0000000140667CC0
 bool sub_0000000140CFB960(D2UIPointStrc tPoint)const;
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

// Whether a point lies inside the ellipse that fills the widget's rectangle (position from 0x140667CC0, scaled size
// from 0x1401891A0): ((x - cx) / rx)^2 + ((y - cy) / ry)^2 <= 1, written as squares over squares.
// 0x0000000140CFB960
bool D2UIWidgetStrc::sub_0000000140CFB960(D2UIPointStrc tPoint)const {
    const D2UIPointStrc tPosition=sub_0000000140667CC0();
    const D2UIPointStrc tSize=sub_00000001401891A0();
    float fRadiusX=(float)tSize.nX*0.5f;
    float fRadiusY=(float)tSize.nY*0.5f;
    float fDeltaX=(float)tPoint.nX-((float)tPosition.nX+fRadiusX);
    float fDeltaY=(float)tPoint.nY-((float)tPosition.nY+fRadiusY);
    return (fDeltaX*fDeltaX)/(fRadiusX*fRadiusX)+(fDeltaY*fDeltaY)/(fRadiusY*fRadiusY)<=1.0f;
}

}
