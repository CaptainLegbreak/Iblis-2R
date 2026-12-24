extern "C" void*memset(void*,int,unsigned long long);
struct D2UnitStrc;struct Unit;struct Unit_14006C8A0;struct Room_14006C8A0;
struct Point{int x,y;};struct Path{unsigned short pad0,x,pad4,y;};struct StaticPath{char pad[0x10];Point point;};
struct D2UnitStrc{int type;char pad4[0x34];union{Path*path;StaticPath*fixed;};};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"full actual descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210
bool sub_000000014023D910(D2UnitStrc*); // 0x000000014023D910
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x000000014006C8A0
int sub_0000000140180A70(Unit*,int*,int*); // 0x0000000140180A70
bool ResolveProjectileAim(D2UnitStrc*,D2UnitStrc*,int,int,int*,int*); // 0x00000001402946A0
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->fixed->point.x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->fixed->point.y;default:if(u->path)return u->path->y;return 0;}}
// Complete primary Skills.cpp604..640 FireMissileAtTarget; nine current inputs independently corroborated by full owned1BA2A0 caller (explicitcastId fifth). Same ordinary predictiveaim modernextension fullysource-correlated by independently exact1B7840 and3AF750; API staysOPAQUE, no childbody/parity/clobber claim.
// 0x0000000140181080
D2UnitStrc*SKILLS_FireMissileAtTarget(int missile,D2UnitStrc*u,int skill,int level,int castId,int offsetX,int offsetY,int targetX,int targetY){
 D2MissileStrc params;memset(&params,0,sizeof params);params.flags=0x21;params.owner=u;params.x=(int)((unsigned)X(u)+(unsigned)offsetX);params.y=(int)((unsigned)Y(u)+(unsigned)offsetY);params.skill=skill;params.level=level;params.castId=castId;params.missile=missile;
 if(targetX&&targetY){params.targetX=targetX;params.targetY=targetY;}
 else{bool aimed=false;if(sub_000000014023D910(u)){auto target=reinterpret_cast<D2UnitStrc*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(target)aimed=ResolveProjectileAim(u,target,params.missile,params.level,&params.targetX,&params.targetY);}if(!aimed&&!sub_0000000140180A70(reinterpret_cast<Unit*>(u),&params.targetX,&params.targetY))return nullptr;}
 if(!params.targetX||!params.targetY)return nullptr;return reinterpret_cast<D2UnitStrc*>(sub_0000000140110210(&params,0));
}
