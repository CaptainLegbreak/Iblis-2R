#include <algorithm>
// Full guarded2E0520 prologue consumes EDX/R8D as32-bit indices (EDI/ESI andunsignedbounds), not byte formals.
#include "D2Assert.h"
// Non-original minimal monster component/item-table prefixes; actual sorted code-index table lookup retained.
struct Monster{char p[8];unsigned char components[16];};struct Unit{int type;char p4[0xc];Monster* monster;char p18[0x1a5];unsigned char version;};struct ItemRecord{char p[0x13f];unsigned char value;char tail[0x80];};struct Table_1407D2F30;struct Tables{char p[0x258];Table_1407D2F30* codes;char p260[0x1360];ItemRecord* items;};struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x00000001407D2F30
int sub_00000001402E0520(Unit*,unsigned,unsigned); // 0x00000001402E0520
inline const unsigned char& Max(const unsigned char& a,const unsigned char& b){return b>a?b:a;}
inline unsigned char* Components(Unit* unit){if(!unit||unit->type!=1||!unit->monster)return nullptr;return unit->monster->components;}
// 0x00000001402990C0
unsigned char sub_00000001402990C0(Unit* unit){if(!unit||unit->type!=1)return 0;unsigned char maximum=0;auto components=Components(unit);if(!components)return 0;for(int i=0;i<16;++i){unsigned code=sub_00000001402E0520(unit,(unsigned char)i,components[i]);if(!code||code==0x2074696c||code==0x2064656d||code==0x20797668)continue;auto version=unit->version;D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].pDataTables;int index=sub_00000001407D2F30(tables->codes,code);if(index<0)continue;auto item=&tables->items[index];if(!item)continue;auto value=item->value;maximum=Max(maximum,value);}return maximum;}


