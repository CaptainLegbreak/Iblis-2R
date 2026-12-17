#include "D2Assert.h"
#include <cstring>
struct Table_1407D2F30;
struct Data{char pad[0x1b8];Table_1407D2F30* table;};
struct Slot{Data* data;void* other;};
extern Slot g_aDataTables[]; // 0x141E14C40
// iblis: differs Observed per-version prefix with lookup table at1B8; other functions use other fields.
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x1407D2F30
// 0x1402C1E50
int sub_00000001402C1E50(unsigned char version,const char* text,int* out){*out=0;unsigned key;char* p=reinterpret_cast<char*>(&key);if(!text[0]){p[0]=' ';p[1]=' ';p[2]=' ';p[3]=' ';}else{p[0]=text[0];if(!text[1]){p[1]=' ';p[2]=' ';p[3]=' ';}else{p[1]=text[1];if(!text[2])p[2]=p[3]=' ';else{p[2]=text[2];int last=(unsigned char)text[3];if(!last)last=' ';p[3]=last;}}}D2_ASSERT(version>=1&&version<=3);return sub_00000001407D2F30(g_aDataTables[version].data->table,key);}
