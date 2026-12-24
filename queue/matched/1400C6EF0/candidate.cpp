#include "D2Assert.h"
struct Overlay{int type;char unknown4[0x3C];void*resource;char unknown48[0x68];Overlay*next;};
static_assert(sizeof(Overlay)==0xB8,"independent matched02EF90 pool block extent and exact0E28D0 nextB0");
struct Gfx{char prefix[0x440];Overlay*overlays;};struct Unit{char prefix[0x78];Gfx*gfx;};
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
struct RemovedEvent{Unit*unit;Overlay*overlay;};
void Notify(char*,const RemovedEvent*); // 0x14006E4A0
// iblis: differs same established generic Events/Notify API; actual local payload is exactly the observed two-pointer Unit/Overlay value, not bool/stat event.
struct Light_140087830;
void sub_0000000140087A40(Light_140087830* pLight);   // 0x0000000140087A40
void sub_00000001400C6D30(Unit*,Gfx*,Overlay*); // 0x1400C6D30
// Source-known RecalcStateOverlays role, actual current Unit/Gfx/Node order retained (classic Gfx/Unit swapped).
void sub_0000000140B4DDE0(void*,char*); // 0x140B4DDE0
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D22C70; // 0x141D22C70
struct _RTL_SRWLOCK{void*Ptr;};extern _RTL_SRWLOCK g_0000000141D22D08; // 0x141D22D08
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
// Pool deallocation ABI independently verified matched0C9C60; actual B8pool/lock independently verified02EF90, staysopaque.
inline Gfx*GetGfx(Unit*u){if(!u)return nullptr;return u->gfx;}
// Complete primary ENGINE/Gfx.cpp1856 RemoveStateOverlay, independent exact0E28D0 caller proves two-pointer input roles.
// Modern removed-event and locked pool replacement of FOG_Free use already-known generic APIs, no downstreambody work.
// 0x1400C6EF0
void sub_00000001400C6EF0(Unit*u,Overlay*wanted){auto gfx=GetGfx(u);D2_ASSERT(gfx);Overlay*previous=nullptr;auto node=gfx->overlays;Advance:if(node&&node!=wanted){previous=node;node=node->next;goto Advance;}if(!node)return;auto signal=((char*)Events())+0x328;RemovedEvent event={u,node};Notify(signal,&event);if(node->resource){sub_0000000140087A40((Light_140087830*)node->resource);node->resource=nullptr;}if(previous)previous->next=node->next;else gfx->overlays=node->next;if(node->type==8)sub_00000001400C6D30(u,gfx,node);AcquireSRWLockExclusive(&g_0000000141D22D08);sub_0000000140B4DDE0(&g_0000000141D22C70,reinterpret_cast<char*>(node));ReleaseSRWLockExclusive(&g_0000000141D22D08);}

