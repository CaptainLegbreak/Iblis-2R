
## 2r-lanes0406-esk (esk), 2026-12-19 20:49:43

Full primary Missile.cpp5578 SpawnMissilesInRange, exactHit36 126060 independently proves all six inputs(Unit,missiles,count,range,offset,chance). Three scratch launches: initial1031 normalized used incorrect descriptor nRange member44 (REJECT); corrected actual member5C still1031; real branch-local Limited Random evaluations +source town switch yields1050/native1054. Current full source is faithful corrected1050, earlier metric source with wrong range44 must not be adopted.

Latest instruction LCS has only two commutative address SIB operands (native x+i vs ours i+x), plus Limited helper seed-high load/limit-minus-one scheduling and consequent4B length. All other operations/stack/frame/saves/seed loops align exactly. Real source Limited branches each call Random rather than hoisting one result; Town is actual five-case switch, not OR predicate which compiler bitset-folded. Room and visibility geometry full primary, every actual retail assertion retained. No checker changes, flags, qualifiers, padding, omitted inputs or hidden clobber assumptions.

Current direct2AD3C0 is positively ordinary COLLISION_RayTrace by complete CheckDistanceAndLineOfSight sourceMissile462 and currentcall4slots(Room,begin,end,mask4). It is kept opaque; no helperbody inspection/reconstruction. Native record-local nRange5C, context68 and152extent explicitly retained.
#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct Level{char gap[0x1F8];int id;};struct RoomEx{char gap[0x90];Level*level;};struct D2ActiveRoomStrc{char gap[0x18];RoomEx*extended;};
struct Path{unsigned short fx,x,fy,y;char gap8[8];int staticX,staticY;char gap18[8];D2ActiveRoomStrc*room;};
struct Data{char gap[0xC];short skill,level;};struct Seed{unsigned low,high;};
struct D2UnitStrc{int type;char gap4[0xC];Data*data;char gap18[0x10];Seed seed;char gap30[8];Path*path;char gap40[0xEC];int context;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char gap48[0x14];int range;char gap60[8];int context;char gap6C[4];int initializer,initArg;char gap78[0x20];};static_assert(sizeof(D2MissileStrc)==152,"descriptor");
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct Unit;struct Unit_140067500;Unit*sub_0000000140067500(Unit_140067500*); // 0x140067500
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
D2ActiveRoomStrc*sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x140255D60
struct Point{int x,y;};
int sub_0000000140265650(D2ActiveRoomStrc*,Point*,Point*,unsigned short); // 0x140265650
// Full primary CheckDistanceAndLineOfSight identifies this ordinary COLLISION_RayTrace room/endpoints/mask API; opaque unchanged, all four inputs retained.
inline D2ActiveRoomStrc*Room(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return reinterpret_cast<D2ActiveRoomStrc**>(u->path)[0];default:if(u->path)return u->path->room;return nullptr;}}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int Skill(D2UnitStrc*u){if(u&&Type(u)==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int SkillLevel(D2UnitStrc*u){if(u&&Type(u)==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Context(D2UnitStrc*u){if(u)return u->context;return -1;}
__forceinline unsigned Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
__forceinline int Limited(Seed*s,int n){if(n<=0)return 0;if((n-1)&n)return Random(s)%(unsigned)n;return Random(s)&(unsigned)(n-1);}
inline bool Town(D2ActiveRoomStrc*r){int id=r->extended->level->id;switch(id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
inline bool Visible(int distance,int x,int y,D2ActiveRoomStrc*r,int dx,int dy){if(!r)return false;if(dx*dx+dy*dy>distance)return false;Point begin{x,y},end{x+dx,y+dy};return !sub_0000000140265650(r,&begin,&end,4);}
// Full primary Missile.cpp5578 SpawnMissilesInRange +exactHit36 caller proves all six inputs(range,offset,chance). Room/geometry/line trace/gameplay seed roles are complete primary source. Current fields are observed local room/level views; no dependency implementation or clobber claim.
// 0x1400F5EF0
void sub_00000001400F5EF0(D2UnitStrc*u,const int*missiles,int count,int range,int offset,int chance){if(!UNITS_GetRoom(u))return;D2_ASSERT(u);auto address=reinterpret_cast<unsigned long long>(u)+0x28;if(!address)return;auto seed=&u->seed;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=offset?0x8001:1;p.owner=reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u)));p.skill=Skill(u);p.level=SkillLevel(u);p.context=Context(u);int x=X(u),y=Y(u);int square=range*range;for(int i=-range;i<=range;++i){for(int j=-range;j<=range;++j){if(!Visible(square,x+i,y+j,Room(u),i,j))continue;auto room=sub_0000000140255D60(Room(u),x+i,y+j);if(!room||Town(room))continue;if(offset)p.range=(int)(Random(seed)%25u)+offset-12;p.x=x+i;p.y=y+j;p.missile=missiles[Limited(seed,count)];int roll=Random(seed)%100u;if(roll<chance)sub_0000000140110210(&p,0);}}}
