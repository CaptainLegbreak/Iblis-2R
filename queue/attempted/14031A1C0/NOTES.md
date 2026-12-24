
## 2r-lanes0709-esk (esk), 2026-12-16 21:34:00

Loop invariant hoisting barrier: plain Count(version) asserts1..3; compilerhoists lowerboundguard beforeloop butkeepsupperguard/tablecount eachiteration, raw249 normalized228 vsoriginal214. Full byte-range idiom is semantically equivalent forall256versionvalues (commentedproof), buthoistsentirevalidity/tablecount outside loop andchangesRA, raw246 normalized225. SeparatebooleanValidVersion helper raw244 normalized223 (toolrawdistance1030 best), stillhoists. HasEntry(version,index) predicate reverts249. Originalkeepsunified LEA/CMPAL rangeguard atloophead andtablecount reload eachiteration; no volatile/fakewrites added. Need genuine accessor/lateLTCG body mechanism. Bestsource mayValidVersion variant; full latestsource below.

```cpp
#include "D2Assert.h"
struct Entry {unsigned long long field0;int value;char rest[20];};
struct Records {Entry* data;};
struct Player {char pad[0x98];Records* records;};
struct Unit {int type;char pad4[12];Player* player;char pad18[0x1a5];unsigned char version;};
struct Tables {char pad[0x1300];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs typed table count1300 view.
inline bool HasEntry(unsigned char version,int index){D2_ASSERT(version>=1 && version<=3);return index<g_aDataTables[version].pDataTables->count;}
// 0x000000014031A1C0
int sub_000000014031A1C0(Unit* unit) {
 D2_ASSERT(unit);D2_ASSERT(unit->type==0);
 auto player=unit->player;if(!player)return 0;
 auto records=player->records;if(!records)return 0;
 int sum=0;
 for(int i=0;HasEntry(unit->version,i);++i)sum+=records->data[i].value;
 return sum;
}

```
