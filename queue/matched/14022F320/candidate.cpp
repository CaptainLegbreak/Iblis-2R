#include "D2Assert.h"
// Non-original partial extended stat-list prefix and canonical8-byte stat record.
struct Stats{char pad[0x1c];int flags;};struct Unit{char pad[0x88];Stats* stats;};struct Entry{unsigned key;int value;};
int sub_000000014020FC60(Stats*,int,Entry*,int); // 0x000000014020FC60
// 0x000000014022F320
int sub_000000014022F320(Unit* unit,int* full){if(full)*full=1;int result=0;D2_ASSERT(unit);auto stats=unit->stats;if(stats&&stats->flags<0){Entry entries[64];int count=sub_000000014020FC60(stats,204,entries,64);if(count>0){result=1;if(full){long long n=count;if(n>0){long long i=0;do{int value=entries[i].value;if((value&255)<(value>>8)){*full=0;break;}++i;}while(i<n);}}}}return result;}
