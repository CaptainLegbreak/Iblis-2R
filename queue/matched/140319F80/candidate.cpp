#include "D2Assert.h"
// Non-original quest group and player progression prefixes.
struct Group;struct Record_140316D60{char pad[0x10];Group* group;Record_140316D60* next;};struct Group{char pad[0x10];Record_140316D60* first;};
struct Data{char pad[0x98];Record_140316D60** records;};struct Unit{int type;char pad[0xc];Data* data;};struct Game{char pad[0x106];unsigned char version;};
Record_140316D60* sub_0000000140316D60(unsigned char,Record_140316D60**,int); // 0x0000000140316D60
void sub_0000000140319D20(Game*,Unit*,void*,void*,Record_140316D60*); // 0x0000000140319D20
// 0x0000000140319F80
void sub_0000000140319F80(Game* game,Unit* player,void* a,void* b,int quest){D2_ASSERT(player);D2_ASSERT(player->type==0);auto records=player->data->records;if(!records)return;auto record=sub_0000000140316D60(game->version,records,quest);if(record){sub_0000000140319D20(game,player,a,b,record);if(auto group=record->group){for(auto other=group->first;other;other=other->next){if(other!=record)sub_0000000140319D20(game,player,a,b,other);}}}}
