#include "D2Assert.h"
struct Entry {unsigned long long field0;int value;char rest[20];};
struct Records {Entry* data;};
struct Player {char pad[0x98];Records* records;};
struct Unit {int type;char pad4[12];Player* player;char pad18[0x1a5];unsigned char version;};
struct Tables {char pad[0x1300];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed table count1300 view.
inline bool IsSupportedVersion(unsigned char version){if(version<1)return false;if(version>3)return false;return true;}
inline int Count(unsigned char version){D2_ASSERT(IsSupportedVersion(version));return g_aDataTables[version].pDataTables->count;}
// 0x0000000140365630
int sub_0000000140365630(Unit* unit) {
 D2_ASSERT(unit);D2_ASSERT(unit->type==0);
 auto player=unit->player;if(!player)return 0;
 auto records=player->records;if(!records)return 0;
 int sum=0;
 for(int i=0;i<Count(unit->version);++i)sum+=records->data[i].value;
 return sum;
}
