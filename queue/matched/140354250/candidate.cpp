#include "D2Assert.h"
struct Skill354250 {unsigned short* record;char p8[0x3C];int level;};
struct Skills354250 {void* p0;Skill354250* primary;Skill354250* secondary;};
struct Unit354250 {char p0[0x100];Skills354250* skills;};
void sub_00000001403BAFB0(Unit354250*,int,unsigned short,int); // 0x00000001403BAFB0
// Re-publishes each equipped skill's id and current level.
// 0x0000000140354250
void sub_0000000140354250(Unit354250* unit){D2_ASSERT(unit);auto first=unit->skills->primary;D2_ASSERT(first);sub_00000001403BAFB0(unit,1,*first->record,first->level);auto second=unit->skills->secondary;D2_ASSERT(second);sub_00000001403BAFB0(unit,0,*second->record,second->level);}
