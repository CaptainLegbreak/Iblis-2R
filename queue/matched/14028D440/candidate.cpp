#include "D2Assert.h"
#include <cstring>
struct Table_140761FF0;
struct Data{char pad[0x180];Table_140761FF0* table;};
struct D2DataTablesSlotStrc{Data* data;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x140761FF0
// non-original: reconstructed scalar character-padding helper.
inline int Padded(unsigned char ch){if(!ch)return 32;return ch;}
inline unsigned PackKey(const char* text){unsigned key;char* p=reinterpret_cast<char*>(&key);if(!text[0]){p[0]=' ';p[1]=' ';p[2]=' ';p[3]=' ';return key;}p[0]=text[0];if(!text[1]){p[1]=' ';p[2]=' ';p[3]=' ';return key;}p[1]=text[1];if(!text[2]){p[2]=' ';p[3]=' ';return key;}p[2]=text[2];p[3]=Padded(text[3]);return key;}
// 0x14028D440
int sub_000000014028D440(unsigned char version,const char* text,int* out){*out=0;D2_ASSERT(version>=1&&version<=3);auto table=g_aDataTables[version].data;return sub_0000000140761FF0(table->table,PackKey(text));}
