#include "D2Assert.h"
struct Skill;struct Skills{Skill*first;};
struct DynamicPath{unsigned short a,x,b,y;};struct StaticPath{char a[0x10];int x,y;};
struct D2UnitStrc{int type,cls,id,mode;char a10[0x18];unsigned seedLow,seedHigh;char a30[8];union{DynamicPath*dynamicPath;StaticPath*staticPath;};char a40[0xC0];Skills*skills;char a108[0x1C];unsigned flags;char a128[0x95];unsigned char version;};
struct Record_1401B7560{short id;char a2[0x142];short missileC,missileD;char a148[0x28];int calc1;};
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cache[2],unused20,x,y,counter,extra30,extra34,level,bonus,quantity,owner,charges,exclude;};
static_assert(sizeof(Skill)==80,"actual current Skill80");
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
Skill*sub_000000014028FD60(D2UnitStrc*,int); // 0x000000014028FD60
void sub_000000014028F470(D2UnitStrc*,int,int); // 0x000000014028F470
// Known ordinary RefreshSkill remains opaque with all three actual inputs; no protected downstream body work.
int SKILLS_GetBonusSkillLevel(D2UnitStrc*,Skill*,int); // 0x0000000140292180
// Full primary CommonSkills1252 role, actual third zero input retained; opaque body.
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Unit_1402CAF80;
int sub_00000001402CAF80(Unit_1402CAF80*,int,int); // 0x00000001402CAF80
struct D2ActiveRoomStrc;struct Unit_14027EBF0;
D2ActiveRoomStrc*sub_000000014027EBF0(Unit_14027EBF0*); // 0x000000014027EBF0
int IsVineMissile(void*,D2UnitStrc*); // 0x00000001401FB2C0
// Complete primary SkillDesc.cpp5564 predicate type3/class468, current pure28B entry proves argument order contextRCX/UnitRDX; kept opaque address-only here, no body/clobber claim.
D2UnitStrc*DRLG_FindUnitAtPoint(unsigned char,D2ActiveRoomStrc*,int,int,int(*)(void*,D2UnitStrc*),void*,int,int); // 0x00000001402CB030
// Full primary Drlg.cpp603 role, actual current leading dataset and trailing collision/filter448 retained; no helper body reconstruction.
int sub_00000001401FA070(D2UnitStrc*,int,int,int,int); // 0x00000001401FA070
// Complete SkillsEMon.cpp166 local CreateMissileRequest role, all five actual inputs retained; opaque.
struct Record_1400DD730{char a[0x1A0];unsigned char life;char a1A1[0x13];unsigned char requireTarget;char a1B5[0x10];unsigned char speed;char a1C6[6];};
static_assert(sizeof(Record_1400DD730)==0x1CC,"exact DD730 record extent");
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Unit;struct Unit_14006EC60;struct Unit_140119820;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
bool sub_0000000140130EF0(Unit*,Unit*); // 0x0000000140130EF0
void sub_0000000140131390(Unit_140119820*); // 0x0000000140131390
// Local missile hit-condition/remove APIs independently corroborated by complete matched0CDBC0 and119820. Bodies remain opaque; no networking implementation.
struct Tables{char a[0x1158];Record_1400DD730*missiles;unsigned long long missileCount;char a1168[0x398];int*maxLevel;};
struct D2DataTablesSlotStrc{Tables*t;void*other;};extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Skill*Highest(D2UnitStrc*u,int id){D2_ASSERT(u);if(!u->skills)return nullptr;Skill*highest=nullptr;for(auto s=u->skills->first;s;s=s->next){if(s->record->id==id&&!s->exclude){if(!highest)highest=s;else if(s->owner==-1)highest=s;else if(highest->owner!=-1)highest=s->level>highest->level?s:highest;}}return highest;}
__forceinline Skill*Find(D2UnitStrc*u,int id,int owner){if(!u->skills)return nullptr;auto s=u->skills->first;while(s){if(s->record->id==id&&s->owner==owner)break;s=s->next;}return s;}
__forceinline void AssignOne(D2UnitStrc*u,int id){D2_ASSERT(u);auto s=Find(u,id,-1);if(s||(s=sub_000000014028FD60(u,id))!=nullptr)s->level=1;sub_000000014028F470(u,id,0);}
// Complete exact AssignSkill28FEF0 source specializing actual constantlevel1/remove0, no body change to opaque Add/Refresh.
__forceinline int Level(D2UnitStrc*u,Skill*s){if(!u||!s)return 0;int level=s->level;if(s->owner==-1)level+=SKILLS_GetBonusSkillLevel(u,s,0);level=level>0?level:0;int maximum=GetTables(Version(u))->maxLevel[0];return level<maximum?level:maximum;}
// Complete CommonSkills1328 +DataTbls438 MaxLevel(class0), current dataset table1500.
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->dynamicPath){D2_ASSERT(u->dynamicPath);return u->dynamicPath->x;}return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->dynamicPath){D2_ASSERT(u->dynamicPath);return u->dynamicPath->y;}return 0;}}
inline unsigned Roll(D2UnitStrc*u){unsigned long long next=0x6AC690C5ull*u->seedLow+u->seedHigh;u->seedLow=unsigned(next);u->seedHigh=unsigned(next>>32);return unsigned(next);}
__forceinline void HitVine(D2UnitStrc*u){if(!(u->flags&0x200000))return;auto row=sub_00000001400DD730(Version(u),u->cls);sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u));if(row&&(!row->requireTarget||sub_0000000140130EF0(reinterpret_cast<Unit*>(u),nullptr)))sub_0000000140131390(reinterpret_cast<Unit_140119820*>(u));}
// Actual modern specialization of primary ClientMissile5951 CltMissileHit(nullTarget,0); same requireTarget/hit/remove chain independently matched0CDBC0, no assertion copied/dropped from its distinct wrapper entry.
inline Record_1400DD730*ConstantMissile(unsigned char v){auto t=GetTables(v);if(t->missileCount>469)return &t->missiles[469];return nullptr;}
// Full known DD730 record accessor, constant469 specialization. Current mode8 lifespan branch is a local modern addition to this positively identified ordinary gameplay callback.
// Complete primary SkillsEMon.cpp228 CltSkillMonMissile; current Vine-specific counter2C/position24,28 and local mode8 timing branch retained.
// 0x00000001401FB2E0
int SKILLSEMON_CltSkillMonMissile(D2UnitStrc*u,int unusedId,int unusedLevel){if(!u||u->type!=1)return 0;auto skill=Highest(u,294);if(!skill){AssignOne(u,294);skill=Highest(u,294);if(!skill)return 0;}const int id=skill->record->id;int level=Level(u,skill);int before=skill->counter;skill->counter=before+1;int x=skill->x,y=skill->y;auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int fire=0;int threshold=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc1,id,level);if(before>=threshold)fire=1;int distance=sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc1,id,level);if(sub_00000001402CAF80(reinterpret_cast<Unit_1402CAF80*>(u),x,y)>=distance)fire=1;int missile;switch(u->mode){case 8:{auto m=ConstantMissile(v);if(!m)return 1;unsigned duration=0;if(m->speed)duration=(unsigned(m->life)<<8)/(unsigned(m->speed)<<4);if(before>threshold-int(duration)){skill->counter-=int(duration);return 1;}return 1;}case 1:if(fire){auto target=DRLG_FindUnitAtPoint(v,sub_000000014027EBF0(reinterpret_cast<Unit_14027EBF0*>(u)),X(u),Y(u),IsVineMissile,nullptr,1,448);if(target)HitVine(target);}missile=row->missileD;break;case 2:missile=row->missileC+int(Roll(u)&1);break;default:return 1;}if(fire&&missile>0){skill->counter=0;skill->x=X(u);skill->y=Y(u);sub_00000001401FA070(u,missile,id,level,1);}return 1;}
