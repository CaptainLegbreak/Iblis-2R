#include "D2Assert.h"
struct Unit {int type;char pad4[0x1b9];unsigned char version;};
struct Record_1401B7560 {char pad[0x24];unsigned first,second;char tail[0x2ec-0x2c];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Tables {char pad[0x11f0];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs signed skill record count view11F0.
// 0x0000000140367FB0
int sub_0000000140367FB0(Unit* u,int mode,int id){if(!u||u->type!=0)return 1;auto version=u->version;if(id<0)return 0;D2_ASSERT(version>=1&&version<=3);if(id>=g_aDataTables[version].pDataTables->count)return 0;auto r=sub_0000000140067390(version,id);if(!r)return 0;int result=0;if(mode){if(r->first&0x40000000)return 1;return result;}if(r->second&0x80)result=1;return result;}
