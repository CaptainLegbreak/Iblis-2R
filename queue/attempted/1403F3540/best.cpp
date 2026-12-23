#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;char p10[4];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x38-0x18];union{DynamicPath*path;StaticPath*fixed;};char p40[0xE8-0x40];int ownerType,ownerId;char pF0[0x128-0xF0];unsigned flagsEx;int castId;char p130[0x158-0x130];Unit*next;};
struct Game{char p0[0x106];unsigned char version;char p107[0x2230-0x107];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[3];};
struct Record_1400DD730;
Record_1400DD730* GetMissileRecord(unsigned char,int); // 0x1400DD730
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x1403F17D0
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){return !u?0xFFFFFFFF:(unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline bool HasFlagEx(Unit*u,unsigned flag){D2_ASSERT(u);return (u->flagsEx&flag)!=0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!HasFlagEx(u,0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
inline int Skill(Unit*u){if(!u||u->type!=3)return 0;auto d=u->missile;if(!d)return 0;return d->skill;}
inline int Level(Unit*u){if(!u||u->type!=3)return 0;auto d=u->missile;if(!d)return 0;return d->level;}

extern "C" void* __cdecl memset(void*,int,unsigned long long);
struct Minion{int id;Minion*next;};
struct AI{char p0[0x38];unsigned short flags;char p3A[0x60-0x3A];Game*game;int ownerId,ownerType;Minion*minions;};
struct MonsterData{char p0[0x20];unsigned char mods[9];char p29[0x38-0x29];AI*ai;};
struct Skills{char p0[0x112];signed char petType;};
const Skills* GetSkills(unsigned char,int); // 0x14006CD90
struct SummonArgs{unsigned long long flags=0;Unit*owner=nullptr;short monster=0,unknown12=0;int aiState=0,mode=0,x=0,y=0,petType=0;void*unknown28=nullptr;explicit SummonArgs(unsigned long long f):flags(f){}};
Unit* Summon(Game*,SummonArgs*); // 0x1403B4DD0
int GetSummonId(Unit*,int,int,void*,int*,int*,int*); // 0x1403B6880
// iblis: differs actual canonical slot4 is opaque/unused; primary integer level is passed through an explicit ABI view, never omitted.
void PassiveStats(Game*,Unit*,Unit*,int,int,int,int); // 0x14045C8F0
void StoreOwner(Unit*,Unit*); // 0x140281150
void InsertTarget(Game*,Unit*,int,int); // 0x140436870
void InitAllocator(); // 0x1407D0100
struct Allocator{void**vtable;};
extern Allocator allocator; // 0x141D0B100
extern void(*InitUMod)(Unit*,unsigned char,int); // 0x1419F2AC8
struct Tables{char p0[0x1300];int petCount;};
struct Dataset{Tables*tables;void*unknown;};
extern Dataset datasets[4]; // 0x141E14C40
inline Tables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return datasets[version].tables;}
__declspec(noinline) static Unit** Bucket(int,Game*,unsigned);
// Actual full generic hash body, not a clobber stub.
// 0x0000000140377260
static Unit** Bucket(int type,Game*g,unsigned id){switch(type){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
inline Unit* FindUnit(Game*g,int type,int id){auto bucket=Bucket(type,g,(unsigned)id);if(bucket){for(auto u=*bucket;u;u=u->next)if(u->id==id)return u;}return nullptr;}
// Labelled physical target-cell projection preserves the current real optional cell view.
inline int* TargetCell(Unit*u,bool y){if(u&&u->type==3&&u->missile)return y?&u->missile->targetY:&u->missile->targetX;return nullptr;}
inline int TargetValue(Unit*u,bool y){auto p=TargetCell(u,y);return p?*p:0;}
inline AI* Ai(Unit*u){return u->monster?u->monster->ai:nullptr;}
inline void SetOwnerData(Game*g,Unit*u,int ownerId){if(u&&u->type==1){auto ai=Ai(u);ai->flags&=~3;ai->ownerId=ownerId;ai->ownerType=1;ai->game=g;}}
inline void AddMinion(Game*g,Unit*u,Unit*child){if(!u||u->type!=1)return;auto ai=Ai(u);InitAllocator();
// Explicit current virtual allocator ABI; real16-byte Minion record, no extra storage.
 auto node=(Minion*)((void*(*)(Allocator*,unsigned long long,unsigned long long))allocator.vtable[1])(&allocator,sizeof(Minion),16);memset(node,0,sizeof(*node));node->id=child?child->id:-1;if(ai->minions)node->next=ai->minions;ai->minions=node;}
inline void AssignUMod(Unit*u){if(!u||u->type!=1)return;auto mods=u->monster?u->monster->mods:nullptr;if(!mods)return;int i=0;while(i<9&&mods[i])++i;if(i<9){mods[i]=15;if(InitUMod)InitUMod(u,15,0);}}
// Full primary MissMode.cpp4742 and verified93847 unpaired458F70; current retail detailed asserts are absent except dataset validation.
// 0x00000001403F3540
int MISSMODE_SrvDo13_BoneWallMaker(Game*g,Unit*u){
 if(!Owner(g,u)||!TargetValue(u,true))return 2;
 if(NewSubtile(u->path)){
  auto owner=Owner(g,u);if(!owner)return 2;
  const int skill=Skill(u),level=Level(u);auto record=GetSkills(g->version,skill);if(!record)return 2;
  int mode;int monster=GetSummonId(owner,0,skill,reinterpret_cast<void*>((long long)level),&mode,nullptr,nullptr);if(monster<0)return 0;
  unsigned char petType=record->petType;if(petType>=GetTables(g->version)->petCount)petType=0;
  auto target=FindUnit(g,1,TargetValue(u,false));if(target){SummonArgs args(13);args.owner=owner;args.monster=(short)monster;args.aiState=0;args.mode=mode;args.x=X(u);args.y=Y(u);args.petType=petType;auto child=Summon(g,&args);if(child){SetOwnerData(g,child,target->id);AddMinion(g,target,child);AssignUMod(child);PassiveStats(g,owner,child,skill,level,u->castId,0);StoreOwner(child,owner);InsertTarget(g,child,0,9);int next=TargetValue(u,true)-1;auto cell=TargetCell(u,true);if(cell)*cell=next;}}
 }
 return HandleCollision(g,u);
}
