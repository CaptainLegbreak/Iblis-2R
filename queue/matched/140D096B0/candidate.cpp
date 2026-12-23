#include <intrin.h>
#include <cstring>
// non-original: audited Win64 physical member entry view RCX=self,RDX=out,RAX=out; complete scaled helper source retained and compared.
#define IBLIS_NOINLINE __declspec(noinline)
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct Child_140D096B0;
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char pad53[5];Child_140D096B0** children;unsigned long long count,capacity;D2UIRectStrc tRect;float fScale;char pad84[4];D2UIRectStrc previous;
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
static IBLIS_NOINLINE D2UIPointStrc* ScaledPhysical_140D096B0(const D2UIWidgetStrc* p,D2UIPointStrc* out) {float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
*out=static_cast<const D2UIPointStrc&>(result);return out;}

extern unsigned char g_0000000141EDAE30[16]; // 0x0000000141EDAE30
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs observed8B load passed to existing15FA50 context; some legacy declarations expose only lowDWORD of this address.
D2UIPointStrc* PositionPhysical_140D096B0(const D2UIWidgetStrc*,D2UIPointStrc*); // 0x0000000140667CC0
// iblis: differs local verified-layout Widget/Point8 prefix views of canonical Widget*/Point* out-return ABI; const receiver view changes no physical register input and asserts no callee preservation. Full position body remains unknown.
void sub_000000014015FA50(unsigned long long); // 0x000000014015FA50
// iblis: differs physical Win64 qword input view of packed cursor coordinates at141EDADD0 (verified15F160 reads its twoDWORDs); legacy void* prototype has identical register bits but implies pointer lifetime escape. No callee body or clobber contract is invented.
namespace {struct Child_140D096B0{void** vtable;char unknown[0x48];bool active;};}
// Actual verified scaled-size chain retained privately; previous rectangle snapshot then active-child layout refresh.
// 0x0000000140D096B0
void sub_0000000140D096B0(D2UIWidgetStrc* self){auto p=self->children;auto end=p+self->count;for(;p!=end;++p){auto child=*p;if(child->active)((void(*)(Child_140D096B0*))child->vtable[6])(child);}self->previous=*(D2UIRectStrc*)g_0000000141EDAE30;unsigned long long context;{D2UIPointStrc posHome,sizeHome;auto pos=PositionPhysical_140D096B0(self,&posHome);D2UIPointStrc posCopy;memcpy(&posCopy,pos,8);auto size=ScaledPhysical_140D096B0(self,&sizeHome);D2UIRectStrc rect;rect.tPosition.nY=posCopy.nY;context=(*(unsigned long long*)&g_0000000141EDADD0);/* non-original: preserve observed context-read phase before reading returned dimensions. */_ReadWriteBarrier();unsigned long long packedSize;memcpy(&packedSize,size,8);rect.tSize.nX=(int)packedSize;rect.tSize.nY=(int)(packedSize>>32);rect.tPosition.nX=posCopy.nX;*(D2UIRectStrc*)g_0000000141EDAE30=rect;}return sub_000000014015FA50(context);}
