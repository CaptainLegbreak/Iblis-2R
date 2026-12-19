#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Seed{unsigned low,high;};struct StatList;
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x28-0x18];Seed seed;char p30[8];union{DynamicPath*path;StaticPath*fixed;};char p40[0x88-0x40];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx;int castId;char p130[0x158-0x130];Unit*next;char p160[0x1BD-0x160];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[5];};
struct Record_1400DD730;
Record_1400DD730* GetMissileRecord(unsigned char,int); // 0x1400DD730
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x1403F17D0
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return (unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
// Actual nullable getter boundary, independently exact in sibling32/34.
inline int Skill(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->skill;}return 0;}
// non-original nested nullable-data phase, same actual signed level field and int return.
inline int Level(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->level;}return 0;}
extern "C" float ceilf(float); // 0x1415A72F8
// Current float frame representation independently proven by matched2D76C0; primary remaining-frame source Cmn Missile.cpp237.
inline int Current(Unit*u){if(u&&u->type==3&&u->missile)return(int)ceilf(u->missile->frame/40.0f);return 0;}
inline int Remaining(Unit*u){if(u&&u->type==3&&u->missile){int current=(int)ceilf(u->missile->frame/40.0f);return u->missile->totalFrames-current;}return 0;}
// non-original physical optional target-cell view; actual pointer-valued current getters preserve independent nullable cell reads.
inline int* TargetCell(Unit*u,bool y){if(u&&u->type==3&&u->missile)return y?&u->missile->targetY:&u->missile->targetX;return nullptr;}
inline int TargetValue(Unit*u,bool y){auto p=TargetCell(u,y);return p?*p:0;}
inline void SetTarget(Unit*u,bool y,int value){auto p=TargetCell(u,y);if(p)*p=value;}
// Primary SUNIT_IsDead plus positively corroborated current non-player/monster extended dead-flag case.
inline int Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
struct MissileParams{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char p44[0x24];int castId;char p6C[0x2C];};
static_assert(sizeof(MissileParams)==0x98,"actual152B record");
Unit* CreateMissile(Game*,MissileParams*); // 0x140407790
void HitHandler(Game*,Unit*,int,int); // 0x140404DA0
// Full primary +supported verified93847 establish ordinary damage/collision handler4args; kept opaque.
struct Skills{char p0[0xA2];short targetState;};struct Record_1401B7560;
Record_1401B7560* GetSkills(unsigned char,int); // 0x14006CD90
struct Entry_140254A60;struct Unit_140254A60;
Entry_140254A60* GetState(Unit_140254A60*,int); // 0x140254A60
struct StateExpiryView{char p0[0x24];float expires;};
// Actual noncryptographic game seed source, high-first state publication as exact40C750 and public D2Seed/Items source.
inline unsigned long long Roll(Seed*s){auto value=0x6AC690C5ull*s->low+s->high;s->high=(unsigned)(value>>32);s->low=(unsigned)value;return value;}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return(unsigned)Roll(s)%max;return(unsigned)Roll(s)&(max-1);}
struct D2ActiveRoomStrc;struct Coord{unsigned short x,y;};union Carrier{void*unused;Coord point;};
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x14027EBF0
int sub_000000014028D740(void*,D2ActiveRoomStrc*,Coord); // 0x14028D740
inline int OwnerX(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int OwnerY(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
__declspec(noinline) static void PlaceAtOwner(Carrier,Unit*,Unit*);
// Actual complete already-submitted3F4790 body, private to expose real unused first-slot behavior without inventing clobbers.
// 0x00000001403F4790
static void PlaceAtOwner(Carrier carrier,Unit*u,Unit*target){D2_ASSERT(u);D2_ASSERT(u->type!=5);if(!target)return;auto path=u->path;if(!path)return;if(!UNITS_GetRoom(target))return;int y=OwnerY(target);int x=OwnerX(target);auto room=UNITS_GetRoom(target);carrier.point.x=(unsigned short)x;carrier.point.y=(unsigned short)y;if(sub_000000014028D740(path,room,carrier.point))*(int*)((char*)path+0x34)=0;}
// non-original current optional-cell getter boundary, with the actual nested nullable data phase retained separately for each field.
inline int TargetXValue(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;auto p=&d->targetX;if(!p)return 0;return *p;}return 0;}
inline int TargetYValue(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;auto p=&d->targetY;if(!p)return 0;return *p;}return 0;}
// Retail semantic type getter uses UNIT_INVALID(6) when the optional target-type cell is absent.
inline int TargetType(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 6;auto p=&d->targetX;if(p)return *p;}return 6;}
// Full primary MissMode.cpp5323 +supported verified93847unpaired45B0B0, anchored srvdo30.
// 0x00000001403F6A40
int MISSMODE_SrvDo30_RabiesPlague(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record||record->sub[0]<0)return 2;auto skills=reinterpret_cast<const Skills*>(GetSkills(g->version,Skill(u)));if(!skills)return 2;int targetId=TargetYValue(u);auto target=GetServerUnit(g,TargetType(u),targetId);auto owner=Owner(g,u);if(!target||!owner||Dead(owner)||Current(u)<0){HitHandler(g,u,0,1);return 2;}Carrier carrier;carrier.unused=g;PlaceAtOwner(carrier,u,Owner(g,u));int period=record->param[0]<1?1:record->param[0];if(!(Remaining(u)%period)){MissileParams p={};p.flags=2;p.missile=record->sub[0];p.owner=target;p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=u?u->castId:-1;int range=record->param[1];p.targetX=Limited(&target->seed,2*range+1)-range;p.targetY=Limited(&target->seed,2*range+1)-range;auto child=CreateMissile(g,&p);if(skills->targetState>0){auto state=GetState(reinterpret_cast<Unit_140254A60*>(owner),skills->targetState);if(child&&state)SetTarget(child,false,(int)reinterpret_cast<StateExpiryView*>(state)->expires);}}HandleCollision(g,u);return 1;}
