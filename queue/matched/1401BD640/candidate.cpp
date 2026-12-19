#include "D2Assert.h"
struct Record_1401B7560{char aData[0x2EC];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs returned Record_1401B7560 pointer follows verified definition; both actual version/id formals retained.
struct SkillRecord{short id;};
struct Skill{SkillRecord* record;Skill* next;char gap10[0x24];int timestamp;char gap38[0xC];int flags;};
struct SkillList{Skill* first;};
struct Unit{char prefix[0x100];SkillList* skills;char gap108[0xB5];unsigned char tableIndex;};
struct Settings_077F30{char prefix[8];int tick;};
extern Settings_077F30* g_0000000141E11688; // 0x0000000141E11688
inline unsigned char Version(Unit* unit){return unit?unit->tableIndex:0;}
inline Skill* First(Unit* unit){D2_ASSERT(unit);return unit->skills?unit->skills->first:nullptr;}
// 0x00000001401BD640
int sub_00000001401BD640(Unit* unit,int id){auto record=sub_000000014006CD90(Version(unit),id);if(record&&(static_cast<unsigned char>(record->aData[0x24])&0x40)){for(auto skill=First(unit);skill;skill=skill->next){if(skill->record->id==id&&skill->flags==-1){skill->timestamp=g_0000000141E11688->tick;return 1;}}}return 0;}

