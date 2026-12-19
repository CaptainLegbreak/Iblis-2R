#include "D2Assert.h"
struct Record_14006CAE0 {char pad[0x32];short base,next;char tail[0x1fc-0x36];};
struct D2DataTablesStrc {char pad[0xf90];Record_14006CAE0* pRecords_1368;unsigned long long nRecords_1368;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
inline Record_14006CAE0* GetRecord(unsigned char v,int id){D2_ASSERT(v>=1&&v<=3);if(id>=0){auto t=g_aDataTables[v].pDataTables;if((unsigned long long)id<t->nRecords_1368)return &t->pRecords_1368[id];}return nullptr;}
// 0x0000000140297A00
int sub_0000000140297A00(unsigned char v,int id,int depth){auto p=sub_000000014006CAE0(v,id);if(!p)return -1;int result=p->base;for(int i=0;i<depth;++i){result=p->next;p=GetRecord(v,result);if(!p)break;}return result;}

