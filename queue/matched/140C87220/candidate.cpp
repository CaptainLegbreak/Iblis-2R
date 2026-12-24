#include <intrin.h>
#include <cstring>
// non-original: audited Win64 physical member entry view RCX=self,RDX=out,RAX=out; complete scaled helper source retained and compared.
#define IBLIS_NOINLINE __declspec(noinline)
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct Child_140C87220;
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char pad53[5];Child_140C87220** children;unsigned long long count,capacity;D2UIRectStrc tRect;float fScale;char pad84[4];D2UIRectStrc previous;
 IBLIS_NOINLINE
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
IBLIS_NOINLINE
static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
IBLIS_NOINLINE
// 0x0000000140154A50
static float sub_0000000140154A50(sub_0000000140154A50_Node* p){return (p->pParent?sub_0000000140154A50(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
IBLIS_NOINLINE
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_140154A90(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}

}

// Returns scaled dimensions from the selected local or parent rectangle.
// 0x0000000140154A90
static IBLIS_NOINLINE D2UIPointStrc* ScaledPhysical_140C87220(const D2UIWidgetStrc* p,D2UIPointStrc* out) {float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
*out=static_cast<const D2UIPointStrc&>(result);return out;}

extern unsigned char g_0000000141DEBB90[16]; // 0x0000000141DEBB90
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
D2UIPointStrc* PositionPhysical_140C87220(const D2UIWidgetStrc*,D2UIPointStrc*); // 0x00000001405F8380
// iblis: differs local verified-layout Widget/Point8 prefix views of canonical Widget*/Point* out-return ABI; const receiver view changes no physical register input and asserts no callee preservation. Full position body remains unknown.
void sub_0000000140133DD0(unsigned long long); // 0x0000000140133DD0
// iblis: differs physical Win64 qword input view of packed cursor coordinates at141DEBB30 (verified15F160 reads its twoDWORDs); legacy void* prototype has identical register bits but implies pointer lifetime escape. No callee body or clobber contract is invented.
namespace {struct Child_140C87220{void** vtable;char unknown[0x48];bool active;};}
// Actual verified scaled-size chain retained privately; previous rectangle snapshot then active-child layout refresh.
// 0x0000000140C87220
void sub_0000000140C87220(D2UIWidgetStrc* self){auto p=self->children;auto end=p+self->count;for(;p!=end;++p){auto child=*p;if(child->active)((void(*)(Child_140C87220*))child->vtable[6])(child);}self->previous=*(D2UIRectStrc*)g_0000000141DEBB90;unsigned long long context;{D2UIPointStrc posHome,sizeHome;auto pos=PositionPhysical_140C87220(self,&posHome);D2UIPointStrc posCopy;memcpy(&posCopy,pos,8);auto size=ScaledPhysical_140C87220(self,&sizeHome);D2UIRectStrc rect;rect.tPosition.nY=posCopy.nY;context=(*(unsigned long long*)&g_0000000141DEBB30);/* non-original: preserve observed context-read phase before reading returned dimensions. */_ReadWriteBarrier();unsigned long long packedSize;memcpy(&packedSize,size,8);rect.tSize.nX=(int)packedSize;rect.tSize.nY=(int)(packedSize>>32);rect.tPosition.nX=posCopy.nX;*(D2UIRectStrc*)g_0000000141DEBB90=rect;}return sub_0000000140133DD0(context);}
