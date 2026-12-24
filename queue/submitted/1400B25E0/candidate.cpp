#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
struct Vec3 { int x,y,z; };
// Full D2ClientGfx.h25 fields, followed by current opaque motion storage.
// Current entire reset and paired pool block establish total extent70.
struct Motion { unsigned flags; Vec3 a,b,d,c; int clientX,clientY,clientZ,param0,param1,frames; unsigned char modernTail[0x24]; };
static_assert(sizeof(Motion)==0x70,"current motion extent");
struct Gfx { char prefix[0x448]; Motion* motion; };
struct Unit { char prefix[0x78]; Gfx* gfx; };
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D22B30; // 0x0000000141D22B30
extern _RTL_SRWLOCK g_0000000141D22BC8; // 0x0000000141D22BC8
// iblis: differs same opaque pool object used by the independently matched motion-free routine.
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object*); // 0x0000000140B4DC60
__forceinline Gfx* CUNIT_GetGfxData(Unit*u){if(!u)return nullptr;return u->gfx;}
__forceinline Motion* GFX_GetGfxMotion(Unit*u){auto g=CUNIT_GetGfxData(u);if(g)return g->motion;return nullptr;}
__forceinline void GFX_SetGfxMotionFlag(Unit*u,Motion*m){auto g=CUNIT_GetGfxData(u);if(g)g->motion=m;}
// Complete Particle.cpp24 source, with ordinary current locked pool allocation.
// 0x00000001400B25E0
void PARTICLE_ResetGfxMotion(Unit*u){auto m=GFX_GetGfxMotion(u);if(!m){AcquireSRWLockExclusive(&g_0000000141D22BC8);m=(Motion*)sub_0000000140B4DC60(&g_0000000141D22B30);ReleaseSRWLockExclusive(&g_0000000141D22BC8);D2_ASSERT(m);}memset(m,0,sizeof(Motion));GFX_SetGfxMotionFlag(u,m);}
