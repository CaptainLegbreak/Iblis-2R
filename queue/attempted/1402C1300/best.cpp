#include "D2Assert.h"
#include <cstring>
struct Table_1407D2F30;
struct Data{char pad[0x130];Table_1407D2F30* table;};
struct Slot{Data* data;void* other;};
extern Slot g_0000000141E14C40[]; // 0x141E14C40
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x1407D2F30
// 0x1402C1300
int sub_00000001402C1300(unsigned char version,const char* text,int* out){*out=0;unsigned key;char* p=reinterpret_cast<char*>(&key);if(!text[0]){p[0]=' ';p[1]=' ';p[2]=' ';p[3]=' ';}else{p[0]=text[0];if(!text[1]){p[1]=' ';p[2]=' ';p[3]=' ';}else{p[1]=text[1];if(!text[2])p[2]=p[3]=' ';else{p[2]=text[2];unsigned int last=(unsigned char)text[3];if(!last)last=' ';p[3]=last;}}}D2_ASSERT(version>=1&&version<=3);return sub_00000001407D2F30(g_0000000141E14C40[version].data->table,key);}
