#include "D2Assert.h"
// Non-original skill-list/unit/client prefixes follow observed word IDs and invalid -1 charge sentinel.
struct SkillRecord{short id;};struct Skill{SkillRecord* record;Skill* next;char p10[0x30];int amount,invalid;};struct Skills{Skill* first;};struct Client;struct Player{char p[0xf0];Client* client;};struct Unit{unsigned type;char p4[4];unsigned id;char pC[4];Player* player;char p18[0xe8];Skills* skills;};struct Item;
int sub_00000001402CEF80(Item*); // 0x00000001402CEF80
void sub_0000000140310F30(Client*,unsigned char,unsigned,unsigned short,unsigned char); // 0x0000000140310F30
// 0x00000001402CF0A0
void sub_00000001402CF0A0(Unit* owner,Item* item,int delta){D2_ASSERT(owner);D2_ASSERT(item);int id=sub_00000001402CEF80(item);if(id==-1)return;auto skills=owner->skills;if(!skills)return;for(auto skill=skills->first;skill;skill=skill->next){if(skill->record->id==id&&skill->invalid==-1){skill->amount+=delta;Client* client=nullptr;if(owner->type==0)client=owner->player->client;sub_0000000140310F30(client,(unsigned char)owner->type,owner->id,(unsigned short)id,(unsigned char)skill->amount);return;}}}
