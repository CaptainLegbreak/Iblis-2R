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
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
Unit*sub_000000014006B290(unsigned); // 0x14006B290
// Source-known unchanged CUNIT local-player API OPAQUE, protected body never inspected/reconstructed.
extern unsigned g_playerIndex; // 0x141DD2314
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical opaque API retained, actual Unit result prefix independently verified1B7730.
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit identity.
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs same actual Unit identity.
void sub_0000000140185220(Unit*); // 0x140185220
// Source-known AttachMoveSkillEndList, keptopaque.
int sub_0000000140226030(Unit*); // 0x140226030
// Source-known collisionpattern API keptopaque.
D2ActiveRoomStrc*sub_0000000140255D60(D2ActiveRoomStrc*,int,int); // 0x140255D60
void sub_0000000140264740(D2ActiveRoomStrc*,int,int,int,unsigned); // 0x140264740
// iblis: differs same actual Room identity and allfive pattern-mask inputs.
inline Unit*Target(Unit*u){return reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));}
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
inline Skill*Highest(Unit*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;auto s=u->skills->first;Skill*best=nullptr;for(;s;s=s->next){if(s->record->id==id&&!s->exclude){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1){if(s->level>best->level)best=s;}}}return best;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline int Town(D2ActiveRoomStrc*r){if(r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;}}return 0;}
int sub_000000014024DA30(Unit*,Unit*,int*,int*); // 0x14024DA30
// Source-known CanLeapTo, no helperbody reconstruction.
int sub_000000014023C940(Unit*,Unit*); // 0x14023C940
// Source-known actual melee-range acquisition wrapper, keptopaque.
int sub_000000014023C6E0(Unit*,Unit*,int,int); // 0x14023C6E0
// Source-known actual melee-range comparison core, allfour modernslots.
int sub_000000014018F7C0(Unit*,Unit*); // 0x14018F7C0
// iblis: differs same actual two Unit prefix identities, canonical targetevent API staysopaque.
void sub_000000014011E210(Unit*,int); // 0x14011E210
// Source-known player-speech API, actual modern20 speechId.
struct Room_140263330;
int sub_00000001402641F0(Room_140263330*,int,int,unsigned short*,unsigned short*,int,int); // 0x1402641F0
// Fullprimary PathMisc707 RayTrace role +knownKnockbackServer seven-slot proof, helperopaque.
// 0x14018F850
int sub_000000014018F850(Unit*u,int id,int unusedLevel){auto skill=Highest(u,id);if(!skill)return 0;if(u==sub_000000014006B290(g_playerIndex)){if(skill->record->id==id&&(skill->flags&1))return 0;}auto target=Target(u);int x=0,y=0;if(!sub_000000014024DA30(u,target,&x,&y)){int range=sub_000000014023C940(u,target);if(target&&sub_000000014023C6E0(u,target,range,0))return sub_000000014018F7C0(u,target);if(u->type!=1)sub_000000014011E210(u,20);return 0;}auto room=UNITS_GetRoom(u);if(!room)return 0;
 D2_ASSERT(u->type!=5);auto path=u->path;const int landingX=x,landingY=y;unsigned short endX=static_cast<unsigned short>(landingX),endY=static_cast<unsigned short>(landingY);const int pattern=sub_0000000140226030(u);if(!sub_00000001402641F0(reinterpret_cast<Room_140263330*>(path->room),static_cast<unsigned short>(X(u)),Y(u),&endX,&endY,pattern,0))return 0;
 sub_0000000140264740(room,landingX,landingY,sub_0000000140226030(u),0x80);skill->auxiliary34=0;skill->param1=landingX;skill->param2=landingY;if(target){skill->param3=target->type;skill->param4=target->id;}else skill->param3=6;skill->flags=0x1080;sub_0000000140185220(u);return 1;}


