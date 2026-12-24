#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs Actual submitted006CD90 returns Record_1401B7560*, older void* caller views discard the type.
struct Entry{short id;};
struct Skill{Entry* record;Skill* next;char pad[0x18];unsigned char active;char pad2[7];int reset;char pad3[12];int level;char pad4[8];int owner;char pad5[4];int source;};
struct SkillList{Skill* first;};
struct Unit{char pad[0x100];SkillList* skills;};
inline Skill* Find(Unit* unit,const int& id){D2_ASSERT(unit);if(!unit->skills)return nullptr;auto skill=unit->skills->first;if(!skill)return nullptr;Skill* best=nullptr;do{if(skill->record->id==id&&!skill->source){if(!best)best=skill;else if(skill->owner==-1)best=skill;else if((unsigned int)best->owner!=-1&&skill->level>best->level)best=skill;}skill=skill->next;}while(skill);return best;}
// 0x1403F8120
int sub_00000001403F8120(Game* game,Unit* unit,int id){if(!sub_0000000140067390(game->version,id))return 0;auto best=Find(unit,id);if(!best)return 0;best->active=1;best->reset=-1;return 1;}
