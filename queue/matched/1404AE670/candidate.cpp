#include "D2Assert.h"
struct Record{char pad[0x1c4];};
// Variable skill-ID storage follows the observed1C4-byte record prefix.
inline unsigned short SkillId(Record* record,long long index){return reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(record)+0x1c4)[index];}
struct SkillRecord{unsigned short id;};
struct Skill{SkillRecord* record;Skill* next;char pad[0x34];int owner;};
struct Skills{Skill* first;};
struct Seed{unsigned low,high;};
struct Unit{char pad[0x28];Seed seed;char pad2[0xd0];Skills* skills;};
struct Output{char pad[0x48];int index,value;};
struct Context{Output* output;char pad[0x20];Record* record;};
struct Choice{int index,value;};
extern const Choice g_00000001417341B0[]; // 0x1417341B0
inline bool HasSkill(Skills* skills,unsigned short id){if(!skills)return false;for(auto skill=skills->first;skill;skill=skill->next)if(skill->record->id==id&&skill->owner==-1)return true;return false;}
inline unsigned Random(Seed* seed){unsigned long long value=0x6ac690c5ULL*seed->low+seed->high;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return(unsigned)value;}
inline int Limited(Seed* seed,int max){if(max<=0)return 0;if((max-1)&max)return Random(seed)%static_cast<unsigned>(max);return Random(seed)&(max-1);}
// 0x1404AE670
void sub_00000001404AE670(void*,Unit* unit,Context* context){D2_ASSERT(unit);int i=0;int selected=Limited(&unit->seed,2);auto record=context->record;auto skills=unit->skills;for(;i<2;++i){selected=(selected+1)%2;int index=g_00000001417341B0[selected].index;unsigned short id=SkillId(record,index);if(HasSkill(skills,id)){context->output->index=index;context->output->value=g_00000001417341B0[selected].value;return;}}context->output->index=0;context->output->value=0;}
