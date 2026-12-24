#include "D2Assert.h"
struct Record_140316D60 {char pad[8];int value;char padc[4];Record_140316D60* next;char tail[8];};
Record_140316D60* sub_0000000140316D60(unsigned char,Record_140316D60**,int); // 0x0000000140316D60
struct Player {char pad[0x98];Record_140316D60** records;};
struct Unit {int type;char pad4[12];Player* player;char pad18[0x1a5];unsigned char version;};
struct Tables {char pad[0x12E0];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
inline Tables* GetTables(Unit* u){D2_ASSERT(u&&u->version>=1&&u->version<=3);return g_aDataTables[u->version].pDataTables;}
// 0x000000014031A2A0
int sub_000000014031A2A0(Unit* u,int index){if(index<=0)return 0;if(index>=GetTables(u)->count)return 0;D2_ASSERT(u->type==0);auto player=u->player;if(!player)return 0;auto records=player->records;if(!records)return 0;auto entry=sub_0000000140316D60(u->version,records,index);return entry->next?entry->next->value:entry->value;}
