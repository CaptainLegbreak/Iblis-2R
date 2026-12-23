#include <cstdint>

#include "D2Assert.h"
// Non-original partial learned-skill chain and state record views.
struct Node{short* data;Node* next;};struct Skills{Node* first;};struct Unit{char pad[0x100];Skills* skills;char p[0xb5];unsigned char version;};struct SkillRecord{char pad[0xb4];short state;};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_000000014028F470(Unit*,int,int); // 0x000000014028F470
inline void State(Unit* unit,int id,int skill){if(id>0){sub_000000014029D1C0((D2UnitStrc*)unit, id, 1);sub_000000014028F470(unit,skill,0);}}
// 0x00000001403B5940
void sub_00000001403B5940(Unit* unit){D2_ASSERT(unit);auto skills=unit->skills;if(skills){for(auto skill=skills->first;skill;skill=skill->next){int id=*skill->data;auto record=(SkillRecord*)((void*)sub_000000014006CD90(unit->version, id));if(record&&record->state>0){State(unit,record->state,id);}}}}
