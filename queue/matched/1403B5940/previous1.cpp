#include "D2Assert.h"
// Non-original partial learned-skill chain and state record views.
struct Node{short* data;Node* next;};struct Skills{Node* first;};struct Unit{char pad[0x100];Skills* skills;char p[0xb5];unsigned char version;};struct SkillRecord{char pad[0xb4];short state;};
void* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
void sub_000000014029D1C0(void*,int,int); // 0x000000014029D1C0
void sub_000000014028F470(Unit*,int,int); // 0x000000014028F470
inline void State(Unit* unit,int id,int skill){if(id>0){sub_000000014029D1C0(unit,id,1);sub_000000014028F470(unit,skill,0);}}
// 0x00000001403B5940
void sub_00000001403B5940(Unit* unit){D2_ASSERT(unit);auto skills=unit->skills;if(skills){for(auto skill=skills->first;skill;skill=skill->next){int id=*skill->data;auto record=(SkillRecord*)sub_000000014006CD90(unit->version,id);if(record&&record->state>0){State(unit,record->state,id);}}}}
