#include "D2Assert.h"
struct Record_1401B7560{char p[0x68];short row;};
struct D2DataTablesStrc{char p[0x1160];int count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
struct Game443D90{char p[0x106];unsigned char version;};
void* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_0000000140442CE0(Game443D90*,void*,int,int,int); // 0x0000000140442CE0
// Non-original table/game/record prefixes, observed signed row and full signed count.
// 0x0000000140443D90
int sub_0000000140443D90(Game443D90* game,void* unit,int id,int value){auto record=(Record_1401B7560*)sub_000000014006CD90(game->version,id);if(!record)return 0;int row=record->row;if(row<0)return 0;auto version=game->version;D2_ASSERT(version>=1&&version<=3);if(row>=g_aDataTables[version].pDataTables->count)return 0;return sub_0000000140442CE0(game,unit,id,value,row);}
