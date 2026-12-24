#include "D2Assert.h"
struct Linked_140067150{char pad[0x15];unsigned char counts[16];char pad25;unsigned char variants[16][12];char tail[0x42];};
Linked_140067150* sub_0000000140067150(unsigned char,int); // 0x0000000140067150
struct Tables{char pad[0x1E0];int*indices;unsigned long long count;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
inline Tables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables;}
// 0x0000000140296770
int sub_0000000140296770(unsigned char version,int id,unsigned component,unsigned variant){if(component>=16)return 0;auto record=sub_0000000140067150(version,id);if(!record||record->counts[component]<=variant)return 0;auto table=GetTables(version);unsigned index=record->variants[component][variant];if(index>=table->count)return 0;return table->indices[index];}
