#include "D2Assert.h"
#include <algorithm>
struct Record_140362190 {int unk,count,limit,baseMax;Record_140362190* parent;Record_140362190* next;};
Record_140362190* sub_0000000140362190(unsigned char,Record_140362190**,int); // 0x0000000140362190
struct Node_140362D30;
void sub_0000000140362D30(void*,void*,Node_140362D30*); // 0x0000000140362D30
struct Player {char pad[0x98];Record_140362190** records;};
struct Unit {int type;char pad4[12];Player* player;};
struct Game {char pad[0x106];unsigned char version;};
inline void UpdateMaximum(Record_140362190* parent){if(parent){int maximum=0;for(auto child=parent->parent;child;child=child->next){int old=maximum;maximum=child->baseMax;maximum=maximum<=old?old:maximum;}parent->count=maximum;}}
// 0x0000000140363180
void sub_0000000140363180(Game* game,Unit* unit,int type,int baseMax,bool update){D2_ASSERT(unit);D2_ASSERT(unit->type==0);auto player=unit->player;D2_ASSERT(player);if(type==1&&baseMax!=1)return;auto records=player->records;if(!records)return;auto entry=sub_0000000140362190(game->version,records,type);if(!entry)return;entry->baseMax=baseMax;auto parent=entry->parent;UpdateMaximum(parent);if(type!=7&&update)sub_0000000140362D30(game,unit,reinterpret_cast<Node_140362D30*>(entry));}


