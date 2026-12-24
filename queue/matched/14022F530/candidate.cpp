#include <algorithm>
// Non-original minimal item-table/unit/bitreader views. The observed eligible-code table contains82 four-byte entries including its final zero entry.
struct ItemData{char p[0x9c];unsigned char realm;};struct Unit{unsigned type;char p4[0xc];ItemData* data;};struct ItemRecord{char p[0x80];unsigned code;char p84[0x139];unsigned char saveRealm;};struct BitReader;
extern const unsigned g_000000014163C480[82]; // 0x000000014163C480
unsigned sub_000000014075C540(BitReader*,unsigned long long); // 0x000000014075C540
// iblis: differs this unit declares it on its own view of the same types
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_14022F530 { Unit* value; };
// 0x000000014022F530
void sub_000000014022F530(Param0_14022F530 unit_p, BitReader* reader, ItemRecord* record, unsigned version){ Unit* unit = unit_p.value;if(version<=99)return;if(version<=101){auto end=g_000000014163C480+82;auto current=std::find(g_000000014163C480,end,record->code);if(current==end)return;}else if(version<104){if(sub_000000014075C540(reader,1))sub_000000014075C540(reader,8);return;}else if(!sub_000000014075C540(reader,1))return;auto realm=sub_000000014075C540(reader,8);if(record->saveRealm&&unit&&unit->type==4&&unit->data)unit->data->realm=(unsigned char)realm;}


