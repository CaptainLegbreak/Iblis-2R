#include <cstdint>

#include "D2Assert.h"
// Non-original partial learned-skill chain and state record views.
struct Node{short* data;Node* next;};struct Skills{Node* first;};struct Unit{char pad[0x100];Skills* skills;char p[0xb5];unsigned char version;};struct SkillRecord{char pad[0xb4];short state;};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_0000000140248460(Unit*,int,int); // 0x0000000140248460
inline void State(Unit* unit,int id,int skill){if(id>0){sub_00000001402554A0((D2UnitStrc*)unit, id, 1);sub_0000000140248460(unit,skill,0);}}
// 0x0000000140369C10
void sub_0000000140369C10(Unit* unit){D2_ASSERT(unit);auto skills=unit->skills;if(skills){for(auto skill=skills->first;skill;skill=skill->next){int id=*skill->data;auto record=(SkillRecord*)((void*)sub_0000000140067390(unit->version, id));if(record&&record->state>0){State(unit,record->state,id);}}}}
