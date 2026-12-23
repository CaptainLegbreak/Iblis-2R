#include <intrin.h>
#include "D2Assert.h"
// Non-original observed AI/skill/path flag prefixes. Function-pointer comparisons are identity only, never calls.
struct SkillData{char pad[0x14];unsigned flags;};struct Skills{char pad[0x18];SkillData* active;};struct Path{char pad[0x48];unsigned flags;};struct Unit{int type;char p4[8];int mode;char p10[0x28];Path* path;char p40[0xc0];Skills* skills;};struct Game;typedef int(*ModeFn_140384AF0)(Game*,Unit*,int,int);
extern ModeFn_140384AF0 g_000000014164C220[]; // 0x000000014164C220
// iblis: differs ModeFn_140384AF0 is exactly the canonical int(*)(Game*,Unit*,int,int) typedef, retained so the marker parser can identify this array.
int sub_00000001403808F0(Game*,Unit*,int,int); // 0x00000001403808F0
int sub_0000000140383EB0(Game*,Unit*,int,int); // 0x0000000140383EB0
int sub_00000001403E1A30(Unit*,int); // 0x00000001403E1A30
// 0x000000014037ABB0
bool sub_000000014037ABB0(Unit* unit){bool active=true;D2_ASSERT(unit);switch(unit->type){case 1:{auto skills=unit->skills;if(skills&&skills->active&&(skills->active->flags&1))active=true;else active=sub_00000001403E1A30(unit,unit->mode)!=0;break;}case 0:{active=false;auto fn=g_000000014164C220[(unsigned)unit->mode];if(fn==sub_00000001403808F0)active=true;else if(fn==sub_0000000140383EB0&&unit->mode!=13){auto skills=unit->skills;if(skills&&skills->active)active=(*(volatile unsigned*)&skills->active->flags&1)!=0;}break;}default:break;}/* non-original compiler boundary retains native independent common type validation; volatile player flag view retains observed DWORD read. */_ReadWriteBarrier();D2_ASSERT(unit->type!=5);return (unit->path->flags&0x20)&&active;}
