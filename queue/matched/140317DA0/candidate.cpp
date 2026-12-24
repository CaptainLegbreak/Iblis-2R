#include "D2Assert.h"
#include <algorithm>
struct Record_140316D60 {int unk,count,limit,baseMax;Record_140316D60* parent;Record_140316D60* next;};
Record_140316D60* sub_0000000140316D60(unsigned char,Record_140316D60**,int); // 0x0000000140316D60
struct Node_140317950;
void sub_0000000140317950(void*,void*,Node_140317950*); // 0x0000000140317950
struct Player {char pad[0x98];Record_140316D60** records;};
struct Unit {int type;char pad4[12];Player* player;};
struct Game {char pad[0x106];unsigned char version;};
inline void UpdateMaximum(Record_140316D60* parent){if(parent){int maximum=0;for(auto child=parent->parent;child;child=child->next){int old=maximum;maximum=child->baseMax;maximum=maximum<=old?old:maximum;}parent->count=maximum;}}
// 0x0000000140317DA0
void sub_0000000140317DA0(Game* game,Unit* unit,int type,int baseMax,bool update){D2_ASSERT(unit);D2_ASSERT(unit->type==0);auto player=unit->player;D2_ASSERT(player);if(type==1&&baseMax!=1)return;auto records=player->records;if(!records)return;auto entry=sub_0000000140316D60(game->version,records,type);if(!entry)return;entry->baseMax=baseMax;auto parent=entry->parent;UpdateMaximum(parent);if(type!=7&&update)sub_0000000140317950(game,unit,reinterpret_cast<Node_140317950*>(entry));}


