#include <algorithm>
// Non-original minimal item-table/unit/bitreader views. The observed eligible-code table contains82 four-byte entries including its final zero entry.
struct ItemData{char p[0x9c];unsigned char realm;};struct Unit{unsigned type;char p4[0xc];ItemData* data;};struct ItemRecord{char p[0x80];unsigned code;char p84[0x139];unsigned char saveRealm;};struct BitReader;
extern const unsigned g_00000001417287B0[82]; // 0x00000001417287B0
unsigned sub_00000001407CD480(BitReader*,unsigned long long); // 0x00000001407CD480
// iblis: differs this unit declares it on its own view of the same types
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_140276200 { Unit* value; };
// 0x0000000140276200
void sub_0000000140276200(Param0_140276200 unit_p, BitReader* reader, ItemRecord* record, unsigned version){ Unit* unit = unit_p.value;if(version<=99)return;if(version<=101){auto end=g_00000001417287B0+82;auto current=std::find(g_00000001417287B0,end,record->code);if(current==end)return;}else if(version<104){if(sub_00000001407CD480(reader,1))sub_00000001407CD480(reader,8);return;}else if(!sub_00000001407CD480(reader,1))return;auto realm=sub_00000001407CD480(reader,8);if(record->saveRealm&&unit&&unit->type==4&&unit->data)unit->data->realm=(unsigned char)realm;}


