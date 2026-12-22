#include "D2Assert.h"
struct Overlay{int type;char unknown4[0x3C];void*resource;char unknown48[0x68];Overlay*next;};
static_assert(sizeof(Overlay)==0xB8,"independent matched02EF90 pool block extent and exact0E28D0 nextB0");
struct Gfx{char prefix[0x440];Overlay*overlays;};struct Unit{char prefix[0x78];Gfx*gfx;};
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
struct RemovedEvent{Unit*unit;Overlay*overlay;};
void Notify(char*,const RemovedEvent*); // 0x1400780C0
// iblis: differs same established generic Events/Notify API; actual local payload is exactly the observed two-pointer Unit/Overlay value, not bool/stat event.
struct Light_140097E80;
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090
void sub_00000001400DE530(Unit*,Gfx*,Overlay*); // 0x1400DE530
// Source-known RecalcStateOverlays role, actual current Unit/Gfx/Node order retained (classic Gfx/Unit swapped).
void sub_0000000140BC8180(void*,char*); // 0x140BC8180
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E11EB0; // 0x141E11EB0
struct _RTL_SRWLOCK{void*Ptr;};extern _RTL_SRWLOCK g_0000000141E11F48; // 0x141E11F48
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
// Pool deallocation ABI independently verified matched0C9C60; actual B8pool/lock independently verified02EF90, staysopaque.
inline Gfx*GetGfx(Unit*u){if(!u)return nullptr;return u->gfx;}
// Complete primary ENGINE/Gfx.cpp1856 RemoveStateOverlay, independent exact0E28D0 caller proves two-pointer input roles.
// Modern removed-event and locked pool replacement of FOG_Free use already-known generic APIs, no downstreambody work.
// 0x1400DE6F0
void sub_00000001400DE6F0(Unit*u,Overlay*wanted){auto gfx=GetGfx(u);D2_ASSERT(gfx);Overlay*previous=nullptr;auto node=gfx->overlays;Advance:if(node&&node!=wanted){previous=node;node=node->next;goto Advance;}if(!node)return;auto signal=((char*)Events())+0x328;RemovedEvent event={u,node};Notify(signal,&event);if(node->resource){sub_0000000140098090((Light_140097E80*)node->resource);node->resource=nullptr;}if(previous)previous->next=node->next;else gfx->overlays=node->next;if(node->type==8)sub_00000001400DE530(u,gfx,node);AcquireSRWLockExclusive(&g_0000000141E11F48);sub_0000000140BC8180(&g_0000000141E11EB0,reinterpret_cast<char*>(node));ReleaseSRWLockExclusive(&g_0000000141E11F48);}

