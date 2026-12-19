#include "D2Assert.h"
struct Record2FFB60{char p0[0x40];int flag;char p44[0x2AC];};
struct Tables2FFB60{char p0[0x1910];Record2FFB60* records;char p1918[0x10];unsigned long long* indices;};
struct D2DataTablesSlotStrc{Tables2FFB60* data;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
struct Object2FFB60{char p0[0x5C];int index;int p60;unsigned mask;};
void sub_00000001402FFC60(unsigned char,Record2FFB60*); // 0x00000001402FFC60
void sub_00000001402FF4E0(unsigned char,Object2FFB60*,Record2FFB60*); // 0x00000001402FF4E0
void sub_00000001402FF770(unsigned char,Object2FFB60*,Record2FFB60*); // 0x00000001402FF770
// Non-original live record/table prefixes for the mask-selected descriptor setup.
// 0x00000001402FFB60
void sub_00000001402FFB60(unsigned char version,Object2FFB60* object){int index=object->index;if(index!=-1){D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].data;D2_ASSERT(index>=0);auto record=table->records+table->indices[index];unsigned mask=object->mask;for(;mask;mask>>=1,++record){if(mask&1){sub_00000001402FFC60(version,record);if(record->flag)sub_00000001402FF4E0(version,object,record);else sub_00000001402FF770(version,object,record);}}}}

