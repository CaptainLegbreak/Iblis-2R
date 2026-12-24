// Complete primary MonUnique.cpp724 plus full VIEW helpers in Unknown_0046ACE0.cpp.
// Modern timer publication is a known opaque component setter; no downstream body work.
#include "D2Assert.h"
extern "C" void* __cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct MissileData{char gap[0x30];int targetX,targetY;};
struct Path{unsigned short a,x,b,y;};
struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;MissileData*data;char gap18[0x20];union{Path*path;StaticPath*staticPath;};};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;int input9=0;char payload7C[0x10];unsigned char input8C=0;char payload8D[3];int input90=0;};
static_assert(sizeof(D2MissileStrc)==152,"actual152B descriptor");
D2UnitStrc* sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
D2UnitStrc* sub_00000001402DFB00(D2ActiveRoomStrc*,int,int); // 0x1402DFB00
D2UnitStrc* sub_0000000140073B10(int); // 0x140073B10
// Known opaque player lookup, protected implementation untouched.
extern int g_PlayerIndex; // 0x141EBE5EC
struct Unit_0000000140280D90;
bool sub_0000000140280D90(Unit_0000000140280D90*); // 0x140280D90
void VIEW_SpawnMissileAtObject173(D2UnitStrc*); // 0x14010BDC0
void sub_000000014014D100(int,int,int,unsigned,int,int,int); // 0x14014D100
struct IdObjectMap_1400F9010;
void sub_000000014010D180(IdObjectMap_1400F9010&,const unsigned long long,const void*); // 0x14010D180
extern IdObjectMap_1400F9010* g_ComponentMap; // 0x141EF6918
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(D2UnitStrc*u){int x;switch(u->type){case 2:case 4:case 5:x=u->staticPath->x;break;default:x=u->path?PathX(u->path):0;break;}return x;}
__forceinline int Y(D2UnitStrc*u){int y;switch(u->type){case 2:case 4:case 5:y=u->staticPath->y;break;default:y=u->path?PathY(u->path):0;break;}return y;}
// Win64 adjusted-member pointer-value projection preserves data-null and adjusted-address-wrap checks.
__forceinline int* TargetX(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x30);}return nullptr;}
__forceinline int* TargetY(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(d)+0x34);}return nullptr;}
inline void SetX(D2UnitStrc*u,int v){if(auto p=TargetX(u))*p=v;}
inline void SetY(D2UnitStrc*u,int v){if(auto p=TargetY(u))*p=v;}
__forceinline D2UnitStrc* Request(D2UnitStrc*u,int missile,int x,int y,int skill,int level,int input9=0){if(!u)return nullptr;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=1;p.owner=u;p.x=x;p.y=y;p.skill=skill;p.level=level;p.castId=-1;p.missile=missile;p.input9=input9;return sub_00000001401316E0(&p,0);}
__forceinline void Death(D2UnitStrc*u,int missile){D2MissileStrc p;memset(&p,0,sizeof p);p.missile=missile;p.owner=u;p.origin=u;p.level=1;p.castId=-1;sub_00000001401316E0(&p,0);}
__forceinline void PlayerRequest(D2UnitStrc*u,int missile){auto player=sub_0000000140073B10(g_PlayerIndex);Request(player,missile,X(u),Y(u),0,1);}
__forceinline void Mephisto(D2UnitStrc*u){D2MissileStrc p;memset(&p,0,sizeof p);p.missile=0x12B;p.owner=u;p.origin=u;p.level=1;p.castId=-1;auto m=sub_00000001401316E0(&p,0);if(m){SetX(m,75);SetY(m,75);}memset(&p,0,sizeof p);p.owner=u;p.level=1;p.origin=u;p.missile=0x166;p.castId=-1;sub_00000001401316E0(&p,0);memset(&p,0,sizeof p);p.missile=0x132;p.owner=u;p.origin=u;p.level=1;p.castId=-1;sub_00000001401316E0(&p,0);}
__forceinline void BloodRaven(D2UnitStrc*u){D2MissileStrc p;memset(&p,0,sizeof p);p.missile=0x11C;p.owner=u;p.origin=u;p.level=1;p.castId=-1;auto m=sub_00000001401316E0(&p,0);if(m)SetX(m,50);memset(&p,0,sizeof p);p.missile=0x128;p.owner=u;p.origin=u;p.level=1;p.castId=-1;sub_00000001401316E0(&p,0);p.missile=0x125;sub_00000001401316E0(&p,0);}
__forceinline void NearObject(D2UnitStrc*u){auto object=sub_00000001402DFB00(UNITS_GetRoom(u),2,0x182);int x,y;if(object){sub_000000014014D100(0x124F,0,0x15E,0,0,0,0);x=X(object);y=Y(object);}else{x=X(u)-15;y=Y(u)-15;}D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x420;p.missile=0x170;p.owner=u;p.origin=u;p.targetX=x;p.targetY=y;p.level=1;p.castId=-1;sub_00000001401316E0(&p,0);}
__forceinline void Ancient(D2UnitStrc*u){D2MissileStrc p;if(!u)return;int id;switch(u->cls){case 0x21C:id=0x1DB;break;case 0x21D:id=0x1DC;break;case 0x21E:id=0x1DA;break;default:return;}auto object=sub_00000001402DFB00(UNITS_GetRoom(u),2,id);if(!object)return;memset(&p,0,sizeof p);p.flags=0x420;p.missile=0x21D;p.owner=u;p.origin=u;p.targetX=X(object);p.targetY=Y(object);p.level=1;p.castId=-1;sub_00000001401316E0(&p,0);}
// Modern local timer setter replaces the classic single global, preserving the same UnitID payload.
__forceinline void Timer(D2UnitStrc*u){int id=u?u->id:-1;sub_000000014010D180(*g_ComponentMap,0x25D52EF20E4035F9ull,&id);}
// 0x1401A8990
void sub_00000001401A8990(D2UnitStrc*u,int unused,int unused2){if(sub_0000000140280D90(reinterpret_cast<Unit_0000000140280D90*>(u)))return;if(!u)return;switch(unsigned(u->cls)){case 0x9C:if(!u->mode)Death(u,0x133);break;case 0x2D:if(!u->mode)VIEW_SpawnMissileAtObject173(u);break;case 0xE5:if(!u->mode)PlayerRequest(u,0x15B);break;case 0xD3:if(!u->mode)PlayerRequest(u,0x16B);break;case 0xF2:if(!u->mode)Mephisto(u);break;case 0xF3:if(!u->mode)Timer(u);break;case 0x100:if(!u->mode){sub_000000014014D100(0x1253,0,250,0,0,0,0);Death(u,0x17B);}break;case 0x16E:if(!u->mode)NearObject(u);break;case 0x11C:if(u->mode==14)PlayerRequest(u,0x161);break;case 0x10B:if(!u->mode)BloodRaven(u);break;case 0x1DF:if(!u->mode){auto m=Request(u,0x25A,X(u),Y(u),0,1,2);if(m)SetX(m,25);}break;case 0x220:if(!u->mode){auto player=sub_0000000140073B10(g_PlayerIndex);auto monster=sub_00000001402DFB00(UNITS_GetRoom(player),1,0x220);if(monster)Request(player,0x271,X(monster),Y(monster),0,1);}break;case 0x21C:case 0x21D:case 0x21E:if(!u->mode)Ancient(u);break;}}
