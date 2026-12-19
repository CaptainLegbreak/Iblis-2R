#include "D2Assert.h"
// Full primary SkillBar225/627; modern local caches and80B Skill fields corroborated current callers/AddSkill.
struct Unit;struct D2ActiveRoomStrc;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;char gap18[8];D2ActiveRoomStrc*room;};
struct Record_1401B7560{short id;char gap2[0x23];unsigned char flagsTown;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX18,cachedY1C,counter20,param1,param2,param3,param4;unsigned short auxiliary34,reserved36;int level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual shared Skill80");
struct Skills{Skill*first,*left,*right,*used;};
struct Unit{unsigned type;int cls,id,mode;char gap10[0x28];Path*path;char gap40[0x79];unsigned char savedPosition;char gapBA[0x1A];unsigned short savedX,savedY;char gapD8[0x28];Skills*skills;char gap108[0x70];unsigned cachedType;int cachedClass,width,height;char gap188[0x35];unsigned char version;};
struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
struct Point{int x,y;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
Unit*sub_0000000140073B10(unsigned); // 0x140073B10
// Source-known unchanged CUNIT local-player API OPAQUE, protected body never inspected/reconstructed.
extern unsigned g_playerIndex; // 0x141EBE5EC
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Canonical opaque API retained, actual Unit result prefix independently verified1B7730.
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit identity.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs same actual Unit identity.
void sub_00000001401BC660(Unit*); // 0x1401BC660
// Source-known AttachMoveSkillEndList, keptopaque.
int sub_000000014026CF30(Unit*); // 0x14026CF30
// Source-known collisionpattern API keptopaque.
D2ActiveRoomStrc*sub_000000014029DA80(D2ActiveRoomStrc*,int,int); // 0x14029DA80
void sub_00000001402AC4B0(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x1402AC4B0
// iblis: differs same actual Room identity and allfive pattern-mask inputs.
inline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));}
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
inline Skill*Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto s=u->skills->first;Skill*best=nullptr;for(;s;s=s->next){if(s->record->id==id&&!s->exclude){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1){if(s->level>best->level)best=s;}}}return best;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline int Town(D2ActiveRoomStrc*r){if(r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;}}return 0;}
int sub_00000001402949F0(Unit*,Unit*,int*,int*); // 0x1402949F0
// Source-known CanLeapTo, no helperbody reconstruction.
int sub_00000001402838E0(Unit*,Unit*); // 0x1402838E0
// Source-known actual melee-range acquisition wrapper, keptopaque.
int sub_0000000140283680(Unit*,Unit*,int,int); // 0x140283680
// Source-known actual melee-range comparison core, allfour modernslots.
int sub_00000001401D1C10(Unit*,Unit*); // 0x1401D1C10
// iblis: differs same actual two Unit prefix identities, canonical targetevent API staysopaque.
void sub_0000000140143630(Unit*,int); // 0x140143630
// Source-known player-speech API, actual modern20 speechId.
struct Room_1402AB0A0;
int sub_00000001402ABF60(Room_1402AB0A0*,int,int,unsigned short*,unsigned short*,int,int); // 0x1402ABF60
// Fullprimary PathMisc707 RayTrace role +knownKnockbackServer seven-slot proof, helperopaque.
// 0x1401D1CA0
int sub_00000001401D1CA0(Unit*u,int id,int unusedLevel){auto skill=Highest(u,id);if(!skill)return 0;if(u==sub_0000000140073B10(g_playerIndex)){if(skill->record->id==id&&(skill->flags&1))return 0;}auto target=Target(u);int x=0,y=0;if(!sub_00000001402949F0(u,target,&x,&y)){int range=sub_00000001402838E0(u,target);if(target&&sub_0000000140283680(u,target,range,0))return sub_00000001401D1C10(u,target);if(u->type!=1)sub_0000000140143630(u,20);return 0;}auto room=UNITS_GetRoom(u);if(!room)return 0;
 D2_ASSERT(u->type!=5);auto path=u->path;const int landingX=x,landingY=y;unsigned short endX=static_cast<unsigned short>(landingX),endY=static_cast<unsigned short>(landingY);const int pattern=sub_000000014026CF30(u);if(!sub_00000001402ABF60(reinterpret_cast<Room_1402AB0A0*>(path->room),static_cast<unsigned short>(X(u)),Y(u),&endX,&endY,pattern,0))return 0;
 sub_00000001402AC4B0(room,landingX,landingY,sub_000000014026CF30(u),0x80);skill->auxiliary34=0;skill->param1=landingX;skill->param2=landingY;if(target){skill->param3=target->type;skill->param4=target->id;}else skill->param3=6;skill->flags=0x1080;sub_00000001401BC660(u);return 1;}


