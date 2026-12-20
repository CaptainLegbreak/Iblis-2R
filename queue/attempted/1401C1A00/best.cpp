#include "D2Assert.h"
struct D2UnitStrc;struct Object_1402019A0;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Seed{unsigned low,high;};struct Skill;struct List{Skill*first;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x10];Seed seed;char gap30[8];Path*path;char gap40[0xC0];List*skills;char gap108[0x1C];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{short id;char prefix[0x82];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x26];int clientCalc[3];char gap178[0x18];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B slots/missileCount1160.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct Skill{Record_1401B7560*record;Skill*next;int mode;unsigned flags;int cachedX,cachedY,counter,param1,param2,param3,param4;unsigned short aux,res;int level,bonus,quantity,owner,charges,exclude;};
// Full primary SKILLS_GetHighestLevelSkillFromSkillId653, modern exclude4C retained. Explicit equivalent source decisions preserve original first-null/owner preference.
inline Skill*Highest(Unit*u,int id){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;auto s=list->first;if(!s)return nullptr;Skill*best=nullptr;for(;s;s=s->next){if(s->record->id!=id||s->exclude)continue;if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1&&s->level>best->level)best=s;}return best;}
inline unsigned long long Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->high=static_cast<unsigned>(n>>32);s->low=static_cast<unsigned>(n);return n;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned n=static_cast<unsigned>(Random(s));if(static_cast<unsigned>(max)&static_cast<unsigned>(max-1))return n%static_cast<unsigned>(max);return n&static_cast<unsigned>(max-1);}
void*sub_0000000140132930(Unit*,int,int,int,int,int,int,int,int,int); // 0x140132930
// Inferred ordinary extracted local offset-request wrapper from complete primary Scatter call: actual ten inputs include modern actor castId atslot9 before range10. No body/clobber reconstruction.
// Complete primary SkillDesc004E1FF0.cpp632, all RNG draws/source checks and callback inputs retained.
// 0x1401C1A00
int sub_00000001401C1A00(Unit*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=Count(v))return 0;auto skill=Highest(u,id);if(!skill)return 0;int frequency=Evaluate(v,u,row->clientCalc[0],id,level);if(frequency<=0)return 0;int spread=Evaluate(v,u,row->clientCalc[1],id,level);if(spread<=0)return 0;int range=Evaluate(v,u,row->clientCalc[2],id,level);if(range<=0)return 0;int counter=skill->param1;skill->param1=static_cast<int>(static_cast<unsigned>(counter)+1u);if(!(counter%frequency)){auto seed=&u->seed;if(!seed)return 0;int width=static_cast<int>(2u*static_cast<unsigned>(spread)+1u);int unitX=X(u);int x=static_cast<int>(Limited(seed,width))-spread;x+=unitX;int unitY=Y(u);int y=static_cast<int>(Limited(seed,width))-spread;y+=unitY;int r=Limited(seed,range);sub_0000000140132930(u,missile,0,0,x,y,id,level,u->castId,r);}return 1;}


