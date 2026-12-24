#include "D2Assert.h"
struct Record {short key;char pad2[10];int x,y;char pad14[8];int group;char tail[0x150-0x20];};
struct Tables {char pad[0x558];Record* records;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs typed record table558/560 view.
// 0x000000014026DFA0
Record* sub_000000014026DFA0(unsigned char version,int mode,int x,int y,Record* previous){D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].pDataTables;++x;++y;short key=mode?100:0;int group=0;Record* first;if(previous){group=previous->group;first=previous+1;}else first=table->records;for(auto p=first,end=table->records+table->count;p!=end;++p)if(p->x==x&&p->y==y&&p->key==key&&(!group||p->group==group))return p;return nullptr;}
