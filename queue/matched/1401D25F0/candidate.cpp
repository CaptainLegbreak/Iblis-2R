#include "D2Assert.h"
// Full primary SkillBar225/627; modern local caches and80B Skill fields corroborated current callers/AddSkill.
struct Unit;struct D2ActiveRoomStrc;
struct Point16{unsigned short x,y;};
struct Path{unsigned short r0,x,r4,y;char gap8[8];unsigned short targetX,targetY;char gap14[0x20];int count;char gap38[8];Unit*owner;char gap48[4];int mode;char gap50[0x14];unsigned collisionMask;char gap68[8];Unit*target;char gap78[0x28];int velocity;int gapA4;int velocity2;char gapAC[0x1C];Point16 points[78];};
struct Record_1401B7560{short id;char gap2[0x23];unsigned char flagsTown;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX18,cachedY1C,counter20,param1,param2,param3,param4;unsigned short auxiliary34,reserved36;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual shared Skill80");
struct Skills{Skill*first,*left,*right,*used;};
struct Unit{int type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x79];unsigned char savedPosition;char gapBA[0x1A];unsigned short savedX,savedY;char gapD8[0x28];Skills*skills;char gap108[0x70];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
struct Point{int x,y;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
Unit*sub_0000000140073B10(int); // 0x140073B10
// Source-known unchanged CUNIT local-player API OPAQUE, protected body never inspected/reconstructed.
extern int g_PlayerIndex; // 0x141EBE5EC
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical opaque API retained, actual Unit result prefix independently verified1B7730.
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit identity.
// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.
__declspec(noalias) int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs same actual Unit identity.
void sub_00000001401BC660(Unit*); // 0x1401BC660
// Source-known AttachMoveSkillEndList, keptopaque.
int PATH_GetUnitCollisionPattern(Unit*); // 0x14026CF30
// Source-known collisionpattern API keptopaque.
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x1402AC4B0
// iblis: differs same actual Room identity and allfive pattern-mask inputs.
__forceinline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Skill*Used(Unit*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
__forceinline Skill*Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto s=u->skills->first;Skill*best=nullptr;for(;s;s=s->next){if(s->record->id==id&&!s->exclude){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1){if(s->level>best->level)best=s;}}}return best;}
// Source-known CanLeapTo, no helperbody reconstruction.
int sub_00000001402838E0(Unit*,Unit*); // 0x1402838E0
// Source-known actual melee-range acquisition wrapper, keptopaque.
int sub_0000000140283680(Unit*,Unit*,int,int*); // 0x140283680
// iblis: differs the same units under the type this unit uses
// Source-known actual melee-range comparison core, allfour modernslots.
int sub_00000001401D1C10(Unit*,Unit*); // 0x1401D1C10
// iblis: differs same actual two Unit prefix identities, canonical targetevent API staysopaque.
// Source-known player-speech API, actual modern20 speechId.
struct Room_1402AB0A0;
// Fullprimary PathMisc707 RayTrace role +knownKnockbackServer seven-slot proof, helperopaque.

void sub_000000014026CD40(Path*,int); // 0x14026CD40
// iblis: differs only by the __restrict of the definition, which a caller has no use for
bool sub_00000001401BCEF0(Unit*,Path*); // 0x1401BCEF0
// iblis: differs ordinary ClientCalculatePath returns actual AL truth value; both source-known inputs preserved.
void sub_00000001401BCBA0(Unit*,int); // 0x1401BCBA0
struct Record_140078690{char prefix[0x3c];unsigned char walk;};
Record_140078690*sub_0000000140078690(unsigned char,int); // 0x140078690
struct MonRow{char prefix[0x68];short velocity;};
MonRow*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs actual consumed CharStats walk3C/MonStats velocity68 projections.
__forceinline int Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline Path*Dynamic(Unit*u){D2_ASSERT(u->type!=5);return u->path;}
__forceinline void Velocity(Path*p,int v){auto owner=p->owner;if(owner){auto list=owner->skills;if(list){auto skill=list->used;if(skill&&(skill->flags&0x1000))return;}}if(v!=p->velocity)p->mode=15;p->velocity=v;p->velocity2=v;}
// Complete primary SkillBar.cpp783; inferred modern local target clearing and post-path notification retained.
// 0x1401D25F0
int sub_00000001401D25F0(Unit*u,int id,int unusedLevel){int type=Type(u);if(type!=0&&(Type(u))!=1)return 0;auto skill=Highest(u,id);auto path=Dynamic(u);if(!skill||!path)return 0;if(u==sub_0000000140073B10(g_PlayerIndex)){if(skill->record->id==id&&(skill->flags&1))return 0;}int x,y;if(!sub_00000001401B7730(u,&x,&y))return 0;auto target=Target(u);int range=sub_00000001402838E0(u,target);if(target&&sub_0000000140283680(u,target,range,nullptr))return sub_00000001401D1C10(u,target);bool player=Type(u)==0;if(target&&player){path->targetX=(unsigned short)x;path->targetY=(unsigned short)y;path->target=nullptr;}unsigned restore=player?0x1C09:0x3C01;unsigned mask=player?0x80:0x100;path->collisionMask=0xC01;sub_000000014026CD40(path,7);if(!sub_00000001401BCEF0(u,path)){path->collisionMask=restore;return 0;}unsigned char version=u->version;if(player){auto row=sub_0000000140078690(version,u->cls);if(row)Velocity(path,row->walk<<8);}else Velocity(path,sub_000000014006CAE0(version,u->cls)->velocity<<8);path->collisionMask=0x401;int n=path->count;if(!n){path->collisionMask=restore;return 0;}int finalX=path->points[n-1].x;int finalY=path->points[n-1].y;int pattern=PATH_GetUnitCollisionPattern(u);auto room=UNITS_GetRoom(u);COLLISION_SetMaskWithPattern(room,finalX,finalY,pattern,mask);skill->flags=1;skill->param1=finalX;skill->param2=finalY;sub_00000001401BCBA0(u,0);sub_00000001401BC660(u);return 1;}