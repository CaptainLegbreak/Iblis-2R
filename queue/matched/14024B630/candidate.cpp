#include "D2Assert.h"
struct Record_1401B7560{short id;char pad2[0x212];short required;};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs concrete skill record pointer is verified by submitted14006CD90.
struct Skill{Record_1401B7560*record;Skill*next;char pad10[0x30];int bonus;char pad3C[8];int owner;};struct Skills{Skill*first;};
struct Unit{char pad[0x100];Skills*skills;char pad108[0xb5];unsigned char version;};
// From Iblis-Codex Skills.cpp SKILLS_GetSkillByIdAndOwner (006437E0), with D2R layouts.
inline Skill* SKILLS_GetSkillByIdAndOwner(Unit*unit,int id,int owner){if(!unit->skills)return nullptr;auto skill=unit->skills->first;while(skill){if((skill->record->id==id)&&(unsigned int)skill->owner==owner)break;skill=skill->next;}
if(!skill)return nullptr;return skill;}
// D2R retains a retail unit assertion before the inlined list query.
inline Skill* SKILLS_GetSkillById(Unit*unit,int id,int owner){D2_ASSERT(unit);return SKILLS_GetSkillByIdAndOwner(unit,id,owner);}
// 0x000000014024B630
int sub_000000014024B630(Unit*unit,int id){auto record=sub_0000000140067390(unit?unit->version:0,id);if(!record)return 0x7fffffff;int required=record->required;auto skill=SKILLS_GetSkillById(unit,id,-1);if(skill)required+=skill->bonus;return required;}
