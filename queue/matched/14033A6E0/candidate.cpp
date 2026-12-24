#include "D2Assert.h"
// Sets the player's quest-record bit for this quest key (key -> bit through the table at 0x141901920) in the
// game's difficulty.
struct Bytes {unsigned char* data;};struct QuestRecord {Bytes* bytes;};
struct PlayerData {char pad00[0xa8];QuestRecord* quests[3];};
struct Unit {int type;char pad04[0xc];PlayerData* player;};
struct Game {char pad00[0x104];unsigned char difficulty;};
struct QuestMap {unsigned short key,pad02;int bit;};
extern QuestMap g_0000000141901920[35]; // 0x0000000141901920
extern int g_dwBitMasks[]; // 0x0000000141578EC0
// 0x000000014033A6E0
void sub_000000014033A6E0(Unit* unit,Game* game,unsigned short key){D2_ASSERT(unit);D2_ASSERT(unit->type==0);auto record=unit->player->quests[game->difficulty];int bit=0;for(int i=0;i<35;++i){if(g_0000000141901920[i].key==key){bit=g_0000000141901920[i].bit;break;}}record->bytes->data[bit>>3]|=g_dwBitMasks[bit&7];}
