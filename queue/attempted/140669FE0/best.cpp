#include <intrin.h>
#include <cstring>
// non-original: audited Win64 physical member entry view RCX=self,RDX=out,RAX=out; complete scaled helper source retained and compared.
#define IBLIS_NOINLINE __declspec(noinline)
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct Child_140669FE0;
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char pad53[5];Child_140669FE0** children;unsigned long long count,capacity;D2UIRectStrc tRect;float fScale;char pad84[4];D2UIRectStrc previous;
 IBLIS_NOINLINE
 D2UIRectStrc GetRect()const; // 0x0000000140667940
};
struct sub_0000000140189160_Node {char unk0x00[0x30];sub_0000000140189160_Node* pParent;char unk0x38[0x48];float fScale;};
IBLIS_NOINLINE
static float sub_0000000140189160(sub_0000000140189160_Node* p); // 0x0000000140189160
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
IBLIS_NOINLINE
// 0x0000000140189160
static float sub_0000000140189160(sub_0000000140189160_Node* p){return (p->pParent?sub_0000000140189160(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
IBLIS_NOINLINE
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_1401891A0(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}

}

// Returns scaled dimensions from the selected local or parent rectangle.
// 0x00000001401891A0
static IBLIS_NOINLINE D2UIPointStrc* ScaledPhysical_140669FE0(const D2UIWidgetStrc* p,D2UIPointStrc* out) {float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
*out=static_cast<const D2UIPointStrc&>(result);return out;}

D2UIPointStrc* PositionPhysical_140669FE0(const D2UIWidgetStrc*,D2UIPointStrc*); // 0x0000000140667CC0
// iblis: differs local verified-layout Widget/Point8 prefix views of canonical Widget*/Point* out-return ABI; const receiver view changes no physical register input and asserts no callee preservation. Full position body remains unknown.

struct UI_669{char unknown[0xB9];bool mode;};
extern UI_669* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
struct Owner_669{char unknown[0xDC8];D2UIWidgetStrc* preferred[8];D2UIWidgetStrc* fallback[8];};
inline bool HasContent(D2UIWidgetStrc*widget){bool mode;if(g_0000000141EF6910)mode=g_0000000141EF6910->mode;else mode=g_0000000141EDE590>0;if(mode)return *reinterpret_cast<void**>(reinterpret_cast<char*>(widget)+0x130)!=nullptr;return *reinterpret_cast<void**>(reinterpret_cast<char*>(widget)+0x138)!=nullptr;}
// Non-original Win64 physical output-entry model; full scaled helper chain independently checked.
// 0x0000000140669FE0
D2UIRectStrc* sub_0000000140669FE0(Owner_669*self,D2UIRectStrc*out,int index){auto widget=self->preferred[index];if(!HasContent(widget))widget=self->fallback[index];D2UIPointStrc posHome;auto pos=PositionPhysical_140669FE0(widget,&posHome);D2UIPointStrc copy;memcpy(&copy,pos,8);D2UIPointStrc sizeHome;auto size=ScaledPhysical_140669FE0(widget,&sizeHome);int y=copy.nY;out->tPosition.nX=copy.nX;/* Non-original compiler boundary preserves observed output write before size snapshot. */_ReadWriteBarrier();unsigned long long packed;memcpy(&packed,size,8);out->tSize.nX=(int)packed;out->tSize.nY=(int)(packed>>32);out->tPosition.nY=y;return out;}


