#include "D2Assert.h"
// Complete primary Client/SKILLS/SkillsMon.cpp930/1153/1218; source-controlled ClientDo75/78/79.
struct Skill{char a[0x24];int x,y;};struct Skills{char a[0x18];Skill*used;};
struct D2UnitStrc{char a[0x100];Skills*skills;char b[0x24];int owner;char c[0x8D];unsigned char version;};
struct Record_1401B7560{char a[0x140];short missileA,missileB;char b[0x20];short sound;char c[0x52];int param[4];};

Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline Skill*Used(D2UnitStrc*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
struct Tables{char a[0x1160];int missiles;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
D2UnitStrc*sub_0000000140132740(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140132740
void sub_000000014027DA00(D2UnitStrc*,int,int); // 0x000000014027DA00
// iblis: differs actual full DWORD coordinate caller view; full verified27DA00 body consumes only low16 stores10/12 and never observes higher bits. Retains all three inputs, same values at every consumed bit.
// Primary PATH_SetTargetPos became actual source-backed Unit coordinate setter; canonical16-bit coordinates preserved.
inline int Owner(D2UnitStrc*u){if(!u)return -1;return u->owner;}
// 0x00000001401FB140
int SKILLSMON_MoveToSkillPos(D2UnitStrc*u,int id,int level){auto v=Version(u);auto rec=sub_000000014006CD90(v,id);if(!rec)return 0;auto skill=Used(u);if(!skill)return 0;const int x=skill->x,y=skill->y;if(!x||!y)return 0;sub_000000014027DA00(u,x,y);const int missile=rec->missileA;if(missile>=0&&missile<GetTables(v)->missiles)sub_0000000140132740(u,missile,x,y,id,level,Owner(u),0,0);return 1;}



