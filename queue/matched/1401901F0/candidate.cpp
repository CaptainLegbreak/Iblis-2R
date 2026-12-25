#include "D2Assert.h"
// Full primary SkillBar225/627; modern local caches and80B Skill fields corroborated current callers/AddSkill.
struct Unit;struct D2ActiveRoomStrc;
struct Point16{unsigned short x,y;};
struct Path{unsigned short r0,x,r4,y;char gap8[8];unsigned short targetX,targetY;char gap14[0x20];int count;char gap38[8];Unit*owner;char gap48[4];int mode;char gap50[0x14];unsigned collisionMask;char gap68[8];Unit*target;char gap78[0x28];int velocity;int gapA4;int velocity2;char gapAC[0x1C];Point16 points[78];};
struct Record_1401B7560{short id;char gap2[0x23];unsigned char flagsTown;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX18,cachedY1C,counter20,param1,param2,param3,param4;unsigned short auxiliary34,reserved36;int unknown38,unknown3C;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==88,"actual shared Skill88");
struct Skills{Skill*first,*left,*right,*used;};
struct Unit{int type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x79];unsigned char savedPosition;char gapBA[0x1A];unsigned short savedX,savedY;char gapD8[0x28];Skills*skills;char gap108[0x70];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
struct Point{int x,y;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
Unit*sub_000000014006B290(int); // 0x14006B290
// Source-known unchanged CUNIT local-player API OPAQUE, protected body never inspected/reconstructed.
extern int g_PlayerIndex; // 0x141DD2314
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical opaque API retained, actual Unit result prefix independently verified1B7730.
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit identity.
// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.
__declspec(noalias) int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs same actual Unit identity.
void sub_0000000140185220(Unit*); // 0x140185220
// Source-known AttachMoveSkillEndList, keptopaque.
int PATH_GetUnitCollisionPattern(Unit*); // 0x140226030
// Source-known collisionpattern API keptopaque.
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x140264740
// iblis: differs same actual Room identity and allfive pattern-mask inputs.
__forceinline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
__forceinline Skill*Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto s=u->skills->first;Skill*best=nullptr;for(;s;s=s->next){if(s->record->id==id&&!s->exclude){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1){if(s->level>best->level)best=s;}}}return best;}
// Source-known CanLeapTo, no helperbody reconstruction.
int sub_000000014023C940(Unit*,Unit*); // 0x14023C940
// Source-known actual melee-range acquisition wrapper, keptopaque.
int sub_000000014023C6E0(Unit*,Unit*,int,int*); // 0x14023C6E0
// iblis: differs the same units under the type this unit uses
// Source-known actual melee-range comparison core, allfour modernslots.
int sub_000000014018F7C0(Unit*,Unit*); // 0x14018F7C0
// iblis: differs same actual two Unit prefix identities, canonical targetevent API staysopaque.
// Source-known player-speech API, actual modern20 speechId.
struct Room_140263330;
// Fullprimary PathMisc707 RayTrace role +knownKnockbackServer seven-slot proof, helperopaque.

void sub_0000000140225E40(Path*,int); // 0x140225E40
// iblis: differs only by the __restrict of the definition, which a caller has no use for
bool sub_0000000140185B70(Unit*,Path*); // 0x140185B70
// iblis: differs ordinary ClientCalculatePath returns actual AL truth value; both source-known inputs preserved.
void sub_00000001401857E0(Unit*,int); // 0x1401857E0
struct Record_14006E750{char prefix[0x3c];unsigned char walk;};
Record_14006E750*sub_000000014006E750(unsigned char,int); // 0x14006E750
struct MonRow{char prefix[0x68];short velocity;};
MonRow*sub_00000001400670E0(unsigned char,int); // 0x1400670E0
// iblis: differs actual consumed CharStats walk3C/MonStats velocity68 projections.
__forceinline int Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline Path*Dynamic(Unit*u){D2_ASSERT(u->type!=5);return u->path;}
__forceinline void Velocity(Path*p,int v){auto owner=p->owner;if(owner){auto list=owner->skills;if(list){auto skill=list->used;if(skill&&(skill->flags&0x1000))return;}}if(v!=p->velocity)p->mode=15;p->velocity=v;p->velocity2=v;}
// Complete primary SkillBar.cpp783; inferred modern local target clearing and post-path notification retained.
// 0x1401901F0
int sub_00000001401901F0(Unit*u,int id,int unusedLevel){int type=Type(u);if(type!=0&&(Type(u))!=1)return 0;auto skill=Highest(u,id);auto path=Dynamic(u);if(!skill||!path)return 0;if(u==sub_000000014006B290(g_PlayerIndex)){if(skill->record->id==id&&(skill->flags&1))return 0;}int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;auto target=Target(u);int range=sub_000000014023C940(u,target);if(target&&sub_000000014023C6E0(u,target,range,nullptr))return sub_000000014018F7C0(u,target);bool player=Type(u)==0;if(target&&player){path->targetX=(unsigned short)x;path->targetY=(unsigned short)y;path->target=nullptr;}unsigned restore=player?0x1C09:0x3C01;unsigned mask=player?0x80:0x100;path->collisionMask=0xC01;sub_0000000140225E40(path,7);if(!sub_0000000140185B70(u,path)){path->collisionMask=restore;return 0;}unsigned char version=u->version;if(player){auto row=sub_000000014006E750(version,u->cls);if(row)Velocity(path,row->walk<<8);}else Velocity(path,sub_00000001400670E0(version,u->cls)->velocity<<8);path->collisionMask=0x401;int n=path->count;if(!n){path->collisionMask=restore;return 0;}int finalX=path->points[n-1].x;int finalY=path->points[n-1].y;int pattern=PATH_GetUnitCollisionPattern(u);auto room=UNITS_GetRoom(u);COLLISION_SetMaskWithPattern(room,finalX,finalY,pattern,mask);skill->flags=1;skill->param1=finalX;skill->param2=finalY;sub_00000001401857E0(u,0);sub_0000000140185220(u);return 1;}