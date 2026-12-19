#include "D2Assert.h"
struct Unit {int type;char pad4[0xc];void* data;int level;char pad1c[0xa4];unsigned char flags;char padc1[0xfc];unsigned char tableIndex;};
struct D2GameStrc;
struct Context {char pad[0x10];D2GameStrc* game;int value;char pad1c[0xa4];unsigned char flags;};
struct Tables {char pad[0x1208];int* counts;char gap[0x10];int stride;int pad1224;short* values;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused08;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed view of the table fields at1208,1220,1228 proved by this function.
int sub_00000001402728E0(Unit*); // 0x00000001402728E0
unsigned short sub_0000000140275C80(Unit*); // 0x0000000140275C80
void sub_00000001403CA010(Unit*,int,int); // 0x00000001403CA010
void sub_00000001403CA310(D2GameStrc*,Unit*,int,int,int,int); // 0x00000001403CA310
inline unsigned char Version(Unit* item) {if(!item)return 0;return item->tableIndex;}
inline Tables* TablesFor(unsigned char version) {D2_ASSERT(version>=1 && version<=3);return g_aDataTables[version].pDataTables;}
// 0x00000001403CAC70
void sub_00000001403CAC70(Unit* item,Context* context) {
 int type=sub_00000001402728E0(item);
 unsigned char version=Version(item);
 if(static_cast<unsigned>(type)>7)return;
 auto table=TablesFor(version);
 int count=table->counts[type];
 if(count<=0)return;
 int entry=table->values[type*table->stride];
 int value=context->value;
 if(!sub_0000000140275C80(item))sub_00000001403CA010(item,value,entry);
 else sub_00000001403CA310(context->game,item,value,entry,count,(context->flags&0x20)?context->value:0);
}
