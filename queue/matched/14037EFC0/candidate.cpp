#include "D2Assert.h"
struct Unit {int type;char pad4[0xc];void* data;int level;char pad1c[0xa4];unsigned char flags;char padc1[0xfc];unsigned char tableIndex;};
struct D2GameStrc;
struct Context {char pad[0x10];D2GameStrc* game;int value;char pad1c[0xa4];unsigned char flags;};
struct Tables {char pad[0x11D0];int* counts;char gap[0x10];int stride;int pad1224;short* values;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused08;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
int sub_000000014022BBD0(Unit*); // 0x000000014022BBD0
unsigned short sub_000000014022EFB0(Unit*); // 0x000000014022EFB0
void sub_000000014037E360(Unit*,int,int); // 0x000000014037E360
void sub_000000014037E660(D2GameStrc*,Unit*,int,int,int,int); // 0x000000014037E660
inline unsigned char Version(Unit* item) {if(!item)return 0;return item->tableIndex;}
inline Tables* TablesFor(unsigned char version) {D2_ASSERT(version>=1 && version<=3);return g_aDataTables[version].pDataTables;}
// 0x000000014037EFC0
void sub_000000014037EFC0(Unit* item,Context* context) {
 int type=sub_000000014022BBD0(item);
 unsigned char version=Version(item);
 if(static_cast<unsigned>(type)>7)return;
 auto table=TablesFor(version);
 int count=table->counts[type];
 if(count<=0)return;
 int entry=table->values[type*table->stride];
 int value=context->value;
 if(!sub_000000014022EFB0(item))sub_000000014037E360(item,value,entry);
 else sub_000000014037E660(context->game,item,value,entry,count,(context->flags&0x20)?context->value:0);
}
