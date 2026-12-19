#include "D2Assert.h"
struct Linked_14006CB50{char pad[0x15];unsigned char counts[16];char pad25;unsigned char variants[16][12];char tail[0x42];};
Linked_14006CB50* sub_000000014006CB50(unsigned char,int); // 0x000000014006CB50
struct Tables{char pad[0x218];int*indices;unsigned long long count;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed index-remap table prefix.
inline Tables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables;}
// 0x00000001402E06E0
int sub_00000001402E06E0(unsigned char version,int id,unsigned component,unsigned variant){if(component>=16)return 0;auto record=sub_000000014006CB50(version,id);if(!record||record->counts[component]<=variant)return 0;auto table=GetTables(version);unsigned index=record->variants[component][variant];if(index>=table->count)return 0;return table->indices[index];}
