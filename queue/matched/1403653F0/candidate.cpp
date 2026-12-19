#include "D2Assert.h"
// Non-original quest group and player progression prefixes.
struct Group;struct Record_140362190{char pad[0x10];Group* group;Record_140362190* next;};struct Group{char pad[0x10];Record_140362190* first;};
struct Data{char pad[0x98];Record_140362190** records;};struct Unit{int type;char pad[0xc];Data* data;};struct Game{char pad[0x106];unsigned char version;};
Record_140362190* sub_0000000140362190(unsigned char,Record_140362190**,int); // 0x0000000140362190
void sub_00000001403650A0(Game*,Unit*,void*,void*,Record_140362190*); // 0x00000001403650A0
// 0x00000001403653F0
void sub_00000001403653F0(Game* game,Unit* player,void* a,void* b,int quest){D2_ASSERT(player);D2_ASSERT(player->type==0);auto records=player->data->records;if(!records)return;auto record=sub_0000000140362190(game->version,records,quest);if(record){sub_00000001403650A0(game,player,a,b,record);if(auto group=record->group){for(auto other=group->first;other;other=other->next){if(other!=record)sub_00000001403650A0(game,player,a,b,other);}}}}
