#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Seed{union{unsigned long long value;struct{unsigned low,high;};};};
struct MissileData{char a[0xC];short skill,level;char a10[0x20];int targetX,targetY;};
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
inline int Skill(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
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
struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(sub_0000000140BC7BB0_Object*,char*); // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_MaskPool; // 0x0000000141E11A60
struct _RTL_SRWLOCK{void*Ptr;};extern _RTL_SRWLOCK g_MaskLock; // 0x0000000141E11AF8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
// Source dLightMap.cpp336 ResetLightSize12, actual current shared mask pool/lock instead of old FOG_Free. Generic pool role independently known, no backend body work.
inline void ResetLight(Light*p){D2_ASSERT(p);p->radius=96;p->targetRadius=96;if(p->mode==2){p->maskReady=0;if(p->mask){AcquireSRWLockExclusive(&g_MaskLock);sub_0000000140BC8180(&g_MaskPool,reinterpret_cast<char*>(p->mask));ReleaseSRWLockExclusive(&g_MaskLock);}p->mask=nullptr;}}
inline int LevelParam(unsigned char v,int id,int level){auto row=sub_000000014006CD90(v,id);if(!row)return 0;if(level<=0)return 0;return (level-1)*row->params[3]+row->params[2];}
// Full primary Missile.cpp591 level-based parameter, dataset snapshot retained from actual caller.
extern const int gaRing5OffsetX[5];extern const int gaRing5OffsetY[5];extern const int gaRing18OffsetX[18];extern const int gaRing18OffsetY[18];
// Complete primary Missile.cpp7361 RingSubMissiles, actual current descriptor castID supplied by original missile.
// 0x0000000140124260
int MISSILE_CltHitRingSubMissiles(D2UnitStrc*u,D2UnitStrc*unused){auto v=Version(u);auto row=GetRecord(v,u);if(!row)return 1;int skill=Skill(u),level=Level(u);if(!sub_000000014006CD90(v,skill))return 1;auto owner=GetOwner(u);int x=X(u),y=Y(u);D2MissileStrc p{};p.flags=0x4001;p.owner=owner;p.skill=skill;p.level=level;p.castId=Owner(u);if(row->hitSub[0]>=0){p.missile=row->hitSub[0];int count=row->hitParams[0];for(int i=0;i<count;++i){p.x=x+gaRing5OffsetX[i%5];p.y=y+gaRing5OffsetY[i%5];sub_00000001401316E0(&p,0);}}if(row->hitSub[1]>=0){p.missile=row->hitSub[1];p.flags=0x8001;p.range=LevelParam(v,skill,level);p.x=x;p.y=y;auto created=static_cast<D2UnitStrc*>(sub_00000001401316E0(&p,0));if(created&&created->light)ResetLight(created->light);}p.flags=0xC001;int index=0;if(row->hitSub[2]>=0){p.missile=row->hitSub[2];index=row->hitParams[1];for(int i=0;i<index;++i){p.x=x+gaRing18OffsetX[i%18];p.y=y+gaRing18OffsetY[i%18];sub_00000001401316E0(&p,0);}}if(row->hitSub[3]>=0){p.missile=row->hitSub[3];int end=index+row->hitParams[2];for(int i=index;i<end;++i){p.x=x+gaRing18OffsetX[i%18];p.y=y+gaRing18OffsetY[i%18];sub_00000001401316E0(&p,0);}}return 1;}
extern const int gaRing5OffsetX[5]={0,4,0,-4,0}; // 0x000000014171C700
extern const int gaRing5OffsetY[5]={0,0,4,0,-4}; // 0x000000014171C3E0
extern const int gaRing18OffsetX[18]={2,-2,0,0,-3,0,3,-1,1,-1,2,-4,-3,-1,0,1,3,4}; // 0x000000014171C280
extern const int gaRing18OffsetY[18]={-2,-2,2,5,3,3,3,2,1,-1,-1,-2,-2,-3,-4,-3,-3,-2}; // 0x000000014171C5B0
// Literal permitted primary7776..7772 array values, current fixed references from source-known callback only.
