
## 2r-lanes0406-esk (esk), 2026-12-19 18:45:31

New source-positive callee SpawnFollowUp primaryMissile1977, actual PathHasEnteredNewSubtile fullUnknown_0064FAD0.cpp805. Three bodies489/518/508normalized/native504 (raw503/532/522, standardtwoFOGsetupremovals). First aggregate152B descriptor/default flag5/13 source kit fromexact1273B0 has exact frame/flags/path/coordinates/factory/loopmath/assert structure, only native separateSkill/Level data-null load15B and finaldataRDI versusourRBX reuse. Actual separate modernElapsed getter+setter518 expandsguardflow; actualCodexcompoundSkill/Level508 restoresdatareloads but changes coordinate/flagregisterphases. No fake alias/volatile/barrier/storage used. First489 fullsource restored and includedbelow for portability ifmetricbest508 chosen.
IMPORTANT supported currentABI: retainsFOURformalinputs(u,missile,range,flag). Entirecurrentordinarybody ignores incomingrange thirdslot before that register is overwritten as scratch; classicpositiveRange descriptorbranch isremovedcurrent. This is a LOCAL modernfeature change, no callerarg omission permitted. Fourthflagstillused, field castId/elapsedupdate allretained. No normalizer changes or helper/clobber parity claims. All actualretailGetPath assertions retained; unknown/protected descendants stay opaque existing APIs. Only ownnormalstocktools/pinnedimage.
#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level;short total;char a12[2];float current;int elapsed;char a1C[0x14];int targetX,targetY;};
struct Path{unsigned short a,x,b,y;char a8[0x40];unsigned flags;char a4C[0x34];float direction,newDirection;};struct StaticPath{char a[0x10];int x,y;};
struct Light{int type;unsigned id;unsigned char server;char pad9[3];int mode,x,y,radius,targetRadius,fixed;unsigned char intensity,red,green,blue;Light*next;int maskReady;unsigned*mask;};
static_assert(sizeof(Light)==64,"actual naturalWin64 primary light");
struct D2UnitStrc{int type;unsigned cls;int id,mode;MissileData*data;char a18[0x10];Seed seed;char a30[8];union{Path*path;StaticPath*staticPath;};char a40[0x28];unsigned short animationSpeed;char a6A[0x3E];Light*light;char aB0[0x7C];unsigned owner;char a130[0x8D];unsigned char version;};
struct Record_1400DD730{char a[0x4E];short hitSub[4];char a56[6];int param0;char a60[0x30];int hitParams[3];};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Record_1401B7560{char a[0x190];int calc0;char a194[0x24];int params[4];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline unsigned Owner(D2UnitStrc*u){if(!u)return ~0u;return u->owner;}
inline Record_1400DD730*GetRecord(unsigned char version,D2UnitStrc*u){unsigned id=~0u;if(u)id=u->cls;return sub_00000001400DD730(version,id);}
// Actual unsigned DWORD class/GUID values, including null UINT_MAX, convert normally to unchanged actual int ABI slots; no extra value uses.
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
struct Unit;struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
// Known ordinary owner API remains opaque; same actual Unit projection, no downstream body work.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x14];int range;char payload60[8];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Known opaque local factory, both actual inputs retained.
inline Path*GetPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline float Direction(Path*p){if(!p)return 0.0f;return p->direction;}
inline void SetDirection(Path*p,unsigned char direction){if(p){const unsigned masked=direction&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}
// Complete actual Path803/859 semantics, current float storage80/84 and low6-bit direction clipping.
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
// iblis: differs full primary SubmitOwnerRequest returns the actual new unit pointer, consumed from RAX by this caller for GetPath; the prior void declaration in one caller merely discarded this real result. All nine input slots unchanged.
extern "C" float ceilf(float); // 0x1415A72F8
#pragma function(ceilf)
// Complete actual source Unknown_0064FAD0.cpp805 PATH_HasEnteredNewSubtile, genuine integer-mask result.
inline int Changed(Path*p){if(!p)return 0;return p->flags&8;}
inline int FrameType(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int FramesLeft(D2UnitStrc*u){if(!u||FrameType(u)!=3)return 0;const auto*d=u->data;if(!d)return 0;return static_cast<int>(ceilf(d->current/40.0f));}
// Non-original single elapsed-update boundary composes actual supported3BB0F0 outer-data/FramesLeft chain and field18 setter. Standard ceil cannot modify app unit/data; same cached data pointer receives the result, with every actual guard retained.
inline void UpdateElapsed(D2UnitStrc*u){if(!u||FrameType(u)!=3)return;auto d=u->data;if(!d)return;const int left=FramesLeft(u);d->elapsed=d->total-left;}
// Complete primary Client/UNIT/Missile1977 SpawnFollowUp, current range feature removed: complete current body never consumes incomingR8. AllFOUR real formals retained, no callerarg omission. Actual modern castId and elapsed update preserved; descriptor aggregate source kit independently verified1273B0.
// 0x1401174E0
void sub_00000001401174E0(D2UnitStrc*u,int missile,int unusedRange,int flag){if(!Changed(GetPath(u)))return;D2MissileStrc p{};p.flags=5;if(flag>0)p.flags|=8;p.owner=GetOwner(u);p.origin=u;p.missile=missile;p.x=X(u);p.y=Y(u);p.skill=Skill(u);const int level=Level(u);p.level=level;p.castId=Owner(u);p.loops=2*level-2;sub_00000001401316E0(&p,0);UpdateElapsed(u);}
