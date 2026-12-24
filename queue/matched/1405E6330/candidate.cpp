struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141735940;   // 0x0000000141735940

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
__forceinline D2UIRectStrc InlineRect_1405E6330(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
struct Size_1405E6330 { int nX, nY; };

// Scaled size of the UI root widget: its rectangle's size times its accumulated scale; zero when there is no UI.
// 0x00000001405E6330
Size_1405E6330 sub_00000001405E6330()
{
    const D2UIWidgetStrc* p = reinterpret_cast<const D2UIWidgetStrc*>(g_0000000141E076A8);
    if (p)
    {
        float scale = (p->pParent ? sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent) : g_0000000141735940) * p->fScale;
        D2UIRectStrc rect = InlineRect_1405E6330(p);
        const D2UIPointStrc size = rect.tSize;
        Size_1405E6330 result;
        result.nX = (int)(size.nX * scale);
        result.nY = (int)(size.nY * scale);
        return result;
    }
    return Size_1405E6330{};
}

}
