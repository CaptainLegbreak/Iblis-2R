#include "D2Assert.h"
struct Record_140362190 {char pad[8];int value;char padc[4];Record_140362190* next;char tail[8];};
Record_140362190* sub_0000000140362190(unsigned char,Record_140362190**,int); // 0x0000000140362190
struct Player {char pad[0x98];Record_140362190** records;};
struct Unit {int type;char pad4[12];Player* player;char pad18[0x1a5];unsigned char version;};
struct Tables {char pad[0x1300];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed table count1300 view.
inline Tables* GetTables(Unit* u){D2_ASSERT(u&&u->version>=1&&u->version<=3);return g_aDataTables[u->version].pDataTables;}
// 0x0000000140365710
int sub_0000000140365710(Unit* u,int index){if(index<=0)return 0;if(index>=GetTables(u)->count)return 0;D2_ASSERT(u->type==0);auto player=u->player;if(!player)return 0;auto records=player->records;if(!records)return 0;auto entry=sub_0000000140362190(u->version,records,index);return entry->next?entry->next->value:entry->value;}
