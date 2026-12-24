// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x19];bool bVisible;bool bFitToParent;char _unk0x53[5];D2UIWidgetStrc** ppChildren;unsigned long long nChildren;char _unk0x68[8];D2UIRectStrc tRect;float fScale;char _unk0x84[4];bool bClip;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 __declspec(noinline)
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

struct Vtbl_1406425A0
{
    void* f0;
    void* f8;
    void* f10;
    void (*f18)(void*);
};
struct Widget;
D2UIPointStrc* PositionPhysical_140C87220(Widget* pWidget, D2UIPointStrc* pOut);   // 0x00000001405F8380
// iblis: differs the physical position as this unit's point type

// Updates (vtable +0x18) each visible child; with clipping on (+0x88), only the children whose rectangle overlaps
// the parent's.
// 0x00000001406425A0
void sub_00000001406425A0(D2UIWidgetStrc* pWidget)
{
    D2UIPointStrc tTemp;
    D2UIPointStrc tPos = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pWidget->pParent), &tTemp);
    D2UIPointStrc tSize = pWidget->pParent->sub_0000000140154A90();
    if (!pWidget->bVisible)
        return;
    D2UIWidgetStrc** ppChild = pWidget->ppChildren;
    D2UIWidgetStrc** ppEnd = ppChild + pWidget->nChildren;
    for (; ppChild != ppEnd; ++ppChild)
    {
        D2UIWidgetStrc* pChild = *ppChild;
        if (!pChild->bVisible)
            continue;
        if (pWidget->bClip)
        {
            D2UIPointStrc tChildPos = *PositionPhysical_140C87220(reinterpret_cast<Widget*>(pChild), &tTemp);
            D2UIPointStrc tChildSize = pChild->sub_0000000140154A90();
            int nRight = tPos.nX + tSize.nX;
            int nChildRight = tChildPos.nX + tChildSize.nX;
            int nChildBottom = tChildSize.nY + tChildPos.nY;
            int nBottom = tPos.nY + tSize.nY;
            int nHeight = (nChildBottom < nBottom ? nChildBottom : nBottom) - (tPos.nY >= tChildPos.nY ? tPos.nY : tChildPos.nY);
            int nWidth = (nChildRight < nRight ? nChildRight : nRight) - (tPos.nX >= tChildPos.nX ? tPos.nX : tChildPos.nX);
            if (nWidth <= 0 || nHeight <= 0)
                continue;
        }
        (*reinterpret_cast<Vtbl_1406425A0**>(pChild))->f18(pChild);
    }
}
