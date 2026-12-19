#include "D2Assert.h"
#include <cstring>
struct Object {char pad[0x5d8];const char* text;};
struct Table_1407D2F30;
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x00000001407D2F30
struct Tables {char pad[0x258];Table_1407D2F30* codes;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed code-index table at258.
extern unsigned char g_0000000141D67CD0; // 0x0000000141D67CD0
// 0x0000000140226550
int sub_0000000140226550(Object* o){const char* s=o->text;char code[4];if(!s[0]){code[0]=' ';code[1]=' ';code[2]=' ';code[3]=' ';}else {code[0]=s[0];if(!s[1]){code[1]=' ';code[2]=' ';code[3]=' ';}else{code[1]=s[1];if(!s[2]){code[2]=' ';code[3]=' ';}else{code[2]=s[2];code[3]=s[3]==0?' ':s[3];}}}auto version=g_0000000141D67CD0;D2_ASSERT(version>=1&&version<=3);unsigned key;std::memcpy(&key,code,4);return sub_00000001407D2F30(g_aDataTables[version].pDataTables->codes,key);}
