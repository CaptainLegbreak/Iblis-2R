#include "D2Assert.h"
#include <cstring>
struct Object {char pad[0x5d8];const char* text;};
struct Table_140761FF0;
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x0000000140761FF0
struct Tables {char pad[0x220];Table_140761FF0* codes;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
extern unsigned char g_0000000141C78ABF; // 0x0000000141C78ABF
// 0x00000001401E27E0
int sub_00000001401E27E0(Object* o){const char* s=o->text;char code[4];if(!s[0]){code[0]=' ';code[1]=' ';code[2]=' ';code[3]=' ';}else {code[0]=s[0];if(!s[1]){code[1]=' ';code[2]=' ';code[3]=' ';}else{code[1]=s[1];if(!s[2]){code[2]=' ';code[3]=' ';}else{code[2]=s[2];code[3]=s[3]==0?' ':s[3];}}}auto version=g_0000000141C78ABF;D2_ASSERT(version>=1&&version<=3);unsigned key;std::memcpy(&key,code,4);return sub_0000000140761FF0(g_aDataTables[version].pDataTables->codes,key);}
