#include "D2Assert.h"
struct D2UnitStrc;struct Object_1401B5340;
struct Path{unsigned short r0,x,r4,y;char gap8[8];int staticX,staticY;};
struct MissileData{unsigned short r0,r2,streamId,streamRange;char gap8[0x28];int targetX,targetY;};
struct Unit{int type,cls,id,mode;MissileData*data;char gap18[0x20];Path*path;char gap40[0xE4];unsigned flags;char gap128[4];int castId;char gap130[0x8D];unsigned char version;};
struct Record_1401B7560{char prefix[0x84];int rangeCalc;char gap88[0xB8];short missileA,missileB,missileC;char gap146[0x4A];int calc0,calc1;char gap198[0x20];int params[8];};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs same actual Skills record fields range84/missile140/142/calc190/194.
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs actual Unit prefix identity, complete source-known target position API opaque.
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;unsigned unused48,unused4C;int frame,activate,attack,range,light;char gap64[4];int castId;char gap6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual standard spawn descriptor");
void*MISSILE_CreateClientMissile(D2MissileStrc*,int); // 0x140110210
// Known modern local CreateClientMissile API, observed second zero input preserved.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Evaluate(unsigned char v,Unit*u,int calc,int id,int level){return sub_000000014028D240(v,reinterpret_cast<Object_1401B5340*>(u),calc,id,level);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Tables{char gap[0x1128];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B slots/missileCount1128.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
int sub_00000001401B4790(Unit*,int); // 0x1401B4790
inline int Type(Unit*u){if(!u)return 6;return u->type;}
inline unsigned Guid(Unit*u){if(!u)return ~0u;return static_cast<unsigned>(u->id);}
inline int*TargetXValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetX;}
inline int*TargetYValue(Unit*u){if(Type(u)!=3||!u->data)return nullptr;return &u->data->targetY;}
inline void TargetX(Unit*u,int v){auto p=TargetXValue(u);if(p)*p=v;}
inline void TargetY(Unit*u,int v){auto p=TargetYValue(u);if(p)*p=v;}
struct D2ItemsTxt{char gap[0x102];unsigned short missile;char gap104[0x2A];short type;};
struct ItemTypeRecord{char gap[0x10];unsigned char throwable;};
D2ItemsTxt*sub_0000000140214DE0(unsigned char,unsigned); // 0x140214DE0
ItemTypeRecord*sub_0000000140226B90(unsigned char,int); // 0x140226B90
// iblis: differs actual ItemType byte10 projection of same source-known record.
Unit*PLAYER_GetWeaponForSkill(Unit*); // 0x14023B720
// iblis: differs actual modern one-input WeaponForSkill API already proved by matched Throw packets; fixed1 classic selector is internal.
int sub_0000000140228C10(Unit*); // 0x140228C10
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit*,int,unsigned short); // 0x14020E7C0
int ITEMSIsA(void*, int); // 0x14022CD00
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*); // 0x140067500
Unit*sub_0000000140180B80(Unit*,int,int,int,int); // 0x140180B80
// iblis: differs actual returned Unit pointer proven by complete source/callers; this caller discards result, allfive inputs retained.
__forceinline int ThrowableInline(Unit*item){if(!item||item->type!=4)return 0;auto r=sub_0000000140214DE0(item->version,item->cls);D2_ASSERT(r);int type=r->type;auto t=sub_0000000140226B90(item->version,type);return t?t->throwable:0;}
__forceinline int Missile(Unit*item){if(item->type!=4)return 0;return sub_0000000140214DE0(item->version,item->cls)->missile;}
// Source-known actual full local offset request Missile.cpp2639, specialized only actual zero offsets/target/range values.
__forceinline void*Offset(Unit*u,int missile,int id,int level,int x,int y){if(!u)return nullptr;int castId=u->castId;Unit*owner=u;if((unsigned int)u->type!=0&&u->type!=1){owner=sub_0000000140067500(reinterpret_cast<Unit_140067500*>(u));if(!owner)return nullptr;}if(!sub_0000000140180A70(u,&x,&y))return nullptr;if(!x||!y)return nullptr;D2MissileStrc p={};p.flags=0x521;p.owner=reinterpret_cast<D2UnitStrc*>(owner);p.x=X(u);p.y=Y(u);p.targetX=x;p.targetY=y;p.gfx=30;p.skill=id;p.level=level;p.castId=castId;p.missile=missile;return MISSILE_CreateClientMissile(&p,0);}
struct AnimView{char gap[0x4C];int sequenceFrame;};
// Complete primary Skills.cpp2496. Full matched Throwable body inlined at first source call, second stays canonical opaque; real calls unchanged.
// 0x14018D6D0
int sub_000000014018D6D0(Unit*u,int id,int level){auto v=Version(u);auto item=PLAYER_GetWeaponForSkill(u);if(!item)return 0;ThrowableInline(item);D2_ASSERT(u);if((reinterpret_cast<AnimView*>(u)->sequenceFrame&~0xFF)>=0x900)u->flags|=0x40;if(!sub_0000000140228C10(item)&&STATLIST_UnitGetItemStatOrSkillStatValue(item,125,0))return 0;int missile=Missile(item);if(missile<=0||missile>=Count(v))return 0;if(ITEMSIsA(reinterpret_cast<void*>(item), 0x26)){if(!Offset(u,missile,id,level,0,0))return 0;}else{sub_0000000140180B80(u,missile,id,level,u->castId);}return 1;}


