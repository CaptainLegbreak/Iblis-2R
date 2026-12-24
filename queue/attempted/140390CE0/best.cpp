#include "D2Assert.h"
// Source-anchored Shrine18 Gem, complete primaryObjMode3573. Current dataset+Op+Record signature and canonical ordinaryinventory/drop API.
struct Inventory;struct Seed{unsigned low,high;};struct Unit{int type;unsigned classId;char gap8[0x20];Seed seed;};struct Game{char gap[0x106];unsigned char version;};struct Op{Game*game;Unit*object;Unit*player;};struct ShrineRecord;
Inventory* InventoryOf(Unit*); // 0x0000000140236970
// iblis: differs same canonical actualInventory prefix getter.
Unit* BackPack(Inventory*,int,Unit*); // 0x00000001402416D0
int DropGem(Game*,Unit*,int,Unit*); // 0x00000001403908F0
// PrimaryDropShrineGem ordinary upgrade/drop role; modern game/player/itemId/oldItem argument order preserved, opaque unchanged.
struct Pair{unsigned key;int value;};struct Table{Pair*data;unsigned long long count;};
int Lookup(const Table*,unsigned); // 0x0000000140761FF0
// iblis: differs exact canonical sorted pair table layout, no algorithm change.
struct ItemRecord{char gap[0xc4];unsigned upgrade;char tail[0xf8];};struct Tables{char gap[0x258];Table*index;char gap260[0x1360];ItemRecord*items;unsigned count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
inline Tables* Data(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
inline ItemRecord* Item(unsigned char version,unsigned id){auto tables=Data(version);if(id<tables->count)return tables->items+id;return nullptr;}
inline int ItemId(unsigned char version,unsigned code){return Lookup(Data(version)->index,code);}
inline unsigned Class(Unit*u){if(!u)return~0u;return u->classId;}
// 0x0000000140390CE0
void D2GAME_SHRINES_Gem(unsigned char dataset,Op*op,ShrineRecord*record){auto inventory=InventoryOf(op->player);auto item=BackPack(inventory,20,nullptr);int upgraded=0;while(item){if(upgraded)return;auto row=Item(op->game->version,Class(item));if(row->upgrade!=' non'){int id=ItemId(op->game->version,row->upgrade);D2_ASSERT(id!=-1);if(DropGem(op->game,op->player,id,item)){upgraded=1;item=nullptr;}}item=BackPack(inventory,20,item);}if(upgraded)return;D2_ASSERT(op->player);auto seed=&op->player->seed;unsigned long long value=seed->high+0x6AC690C5ull*seed->low;seed->high=(unsigned)(value>>32);seed->low=(unsigned)value;int id;switch((unsigned)value%6){case 0:id=ItemId(op->game->version,' wcg');break;case 1:id=ItemId(op->game->version,' rcg');break;case 2:id=ItemId(op->game->version,' gcg');break;case 3:id=ItemId(op->game->version,' bcg');break;case 4:id=ItemId(op->game->version,' ycg');break;default:id=ItemId(op->game->version,' vcg');break;}D2_ASSERT(id!=-1);DropGem(op->game,op->player,id,nullptr);}
