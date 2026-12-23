#include "D2Assert.h"
#include <cstring>
struct Table_1407D2F30;
struct Data{char pad[0x180];Table_1407D2F30* table;};
struct D2DataTablesSlotStrc{Data* data;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// iblis: differs Observed per-version prefix with lookup table at180; other functions use other fields.
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x1407D2F30
// non-original: reconstructed scalar character-padding helper.
inline int Padded(unsigned char ch){if(!ch)return 32;return ch;}
inline unsigned PackKey(const char* text){unsigned key;char* p=reinterpret_cast<char*>(&key);if(!text[0]){p[0]=' ';p[1]=' ';p[2]=' ';p[3]=' ';return key;}p[0]=text[0];if(!text[1]){p[1]=' ';p[2]=' ';p[3]=' ';return key;}p[1]=text[1];if(!text[2]){p[2]=' ';p[3]=' ';return key;}p[2]=text[2];p[3]=Padded(text[3]);return key;}
// 0x1402C1810
int sub_00000001402C1810(unsigned char version,const char* text,int* out){*out=0;D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].data;return sub_00000001407D2F30(table->table,PackKey(text));}
