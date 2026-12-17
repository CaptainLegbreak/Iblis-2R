#include "D2Assert.h"
// Non-original skill-list/unit/client prefixes follow observed word IDs and invalid -1 charge sentinel.
struct SkillRecord{short id;};struct Skill{SkillRecord* record;Skill* next;char p10[0x30];int amount,invalid;};struct Skills{Skill* first;};struct Client;struct Player{char p[0xf0];Client* client;};struct Unit{unsigned type;char p4[4];unsigned id;char pC[4];Player* player;char p18[0xe8];Skills* skills;};struct Item;
int sub_0000000140317F20(Item*); // 0x0000000140317F20
void sub_000000014035C180(Client*,unsigned char,unsigned,unsigned short,unsigned char); // 0x000000014035C180
// 0x0000000140318040
void sub_0000000140318040(Unit* owner,Item* item,int delta){D2_ASSERT(owner);D2_ASSERT(item);int id=sub_0000000140317F20(item);if(id==-1)return;auto skills=owner->skills;if(!skills)return;for(auto skill=skills->first;skill;skill=skill->next){if(skill->record->id==id&&skill->invalid==-1){skill->amount+=delta;Client* client=nullptr;if(owner->type==0)client=owner->player->client;sub_000000014035C180(client,(unsigned char)owner->type,owner->id,(unsigned short)id,(unsigned char)skill->amount);return;}}}
