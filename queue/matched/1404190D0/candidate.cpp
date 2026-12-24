#include "D2Assert.h"
struct Ai{char pad[0x80];int index;};struct Monster{char pad[0x30];Ai*ai;};struct Skill{char pad[0x24];int x,y,id,mode;};struct SkillList{char pad[0x18];Skill*used;};
struct Unit{int type;char pad4[12];Monster*data;char pad18[0xe8];SkillList*skills;char pad108[0xb5];unsigned char version;};struct Game;
struct Tables{char pad[0xF60];int count;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
int sub_00000001402502E0(Unit*,int,int,int,int*,int*,int*); // 0x00000001402502E0
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline Ai* GetAi(Unit*u){if(u&&u->type==1){auto data=u->data;if(data)return data->ai;}return nullptr;}
// Complete actual Skills.cpp4100 and exact3B6880. This caller inlines it; seven realSpawnMode formals retained.
inline int GetSummon(Unit*u,int fromMonster,int skill,int level,int*mode,int*x,int*y){unsigned char version;if(!u)version=0;else version=u->version;int selected=sub_00000001402502E0(u,fromMonster,skill,level,mode,x,y);if(!(selected>=0&&selected<GetTables(version)->count)){selected=GetAi(u)->index;if(selected<=0||selected>=GetTables(version)->count)return -1;}return selected;}
// non-original: independent output-field publication follows current x/y/mode/id phases after all helper calls.
// Full primary SkillAss508 SrvSt62, current params project x24/y28/id2C/mode30; each actual parameter accessor retained as independent assignment.
// 0x00000001404190D0
int sub_00000001404190D0(Game*g,Unit*u,int skillId,int level){D2_ASSERT(u);auto list=u->skills;if(!list)return 0;auto skill=list->used;if(!skill)return 0;int mode,x,y;int id=GetSummon(u,1,skillId,level,&mode,&x,&y);skill->x=x;skill->y=y;skill->mode=mode;skill->id=id;return 1;}
