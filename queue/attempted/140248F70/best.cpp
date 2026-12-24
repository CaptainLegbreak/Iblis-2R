#include "D2Assert.h"
struct Record {short id;};
struct Skill {Record* record;Skill* next;char unknown10[0x28];int level;char unknown3C[8];int owner;};
struct SkillList {Skill* first;};
struct D2UnitStrc {char unknown0[0x100];SkillList* skills;};
void sub_0000000140248B10(D2UnitStrc*,int); // 0x140248B10
Skill* sub_0000000140248D50(D2UnitStrc*,int); // 0x140248D50
void sub_0000000140248460(D2UnitStrc*,int,int); // 0x140248460
// Full source-known ordinary Refresh role kept opaque; modern third physical zero slot retained, meaning unrecovered.
// Literal Skills.cpp632 GetSkillByIdAndOwner, modern retail Unit assertion from the observed caller.
inline Skill* Find(D2UnitStrc* unit,int id,int owner){if(!unit->skills)return 0;Skill* skill=unit->skills->first;if(!skill)return 0;while(skill){if(skill->record->id==id&&skill->owner==owner)break;skill=skill->next;}return skill;}
inline Skill* Get(D2UnitStrc* unit,int id,int owner){D2_ASSERT(unit);return Find(unit,id,owner);}
// Full primary Skills.cpp2976 AssignSkill, all four effective retail input slots retained.
// 0x140248F70
void sub_0000000140248F70(D2UnitStrc* unit,int id,int level,int remove){Skill* skill;if(!level){if(remove){sub_0000000140248B10(unit,id);}else{skill=Get(unit,id,-1);if(!skill){sub_0000000140248D50(unit,id);skill=Get(unit,id,-1);if(!skill)return;}skill->level=0;}}else{skill=Get(unit,id,-1);if(skill||(skill=sub_0000000140248D50(unit,id))!=0){skill->level=level;}}sub_0000000140248460(unit,id,0);}


