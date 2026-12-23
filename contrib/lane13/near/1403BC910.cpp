#include "D2Assert.h"
#include <algorithm>
struct Game {char pad[0x104];bool disabled;char pad105;unsigned char version;};
struct Unit {int type,id;};
struct Entry {short id;char pad2[8];unsigned char index;char tail[17];};
extern Entry g_00000001419EEB50[43]; // 0x00000001419EEB50
struct Record {char pad[8];int value;char tail[0x8c-12];};
struct Tables {char pad[0x100];Record* records;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed records/count view at100/108.
inline int GetId(Unit* p){return p?p->id:-1;}
// 0x00000001403BC910
int sub_00000001403BC910(Game* game,Unit* unit,int value){if(!game->disabled){int id=-1;if(unit)id=unit->id;Entry* found=nullptr;for(int i=0;43>i&&!found;++i)if(g_00000001419EEB50[i].id==id)found=&g_00000001419EEB50[i];if(found){auto version=game->version;D2_ASSERT(version>=1&&version<=3);auto t=g_aDataTables[version].pDataTables;auto index=found->index;if(index<t->count){return std::max(value,t->records[index].value);}}}return value;}

