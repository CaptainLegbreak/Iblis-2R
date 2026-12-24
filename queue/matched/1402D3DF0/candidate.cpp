#include "D2Assert.h"
struct ItemData{char pad[0x18];unsigned flags;};
struct Unit{int type;unsigned id;char pad[8];ItemData* item;char tail[0x1a5];unsigned char version;};
struct Game;
struct Record_140214DE0{char pad[0x142];unsigned char stackable;};
// Actual verified item flag leaf, kept private/noinline so caller IPRA can see its real preserved RCX.
namespace {
__declspec(noinline)
// 0x140227160
unsigned sub_0000000140227160(Unit* unit,unsigned mask)
// iblis: differs same initialized unit/item prefix as canonical D2UnitStrc; actual independently EQUAL body preserved.
{if(unit&&unit->type==4&&unit->item)return unit->item->flags&mask;return 0;}
}
int sub_000000014022BB30(Unit*); // 0x14022BB30
int sub_000000014020FB70(Unit*); // 0x14020FB70
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x140214DE0
int sub_000000014022B9A0(Unit*); // 0x14022B9A0
int sub_00000001402D3B50(Game*,Unit*,int,int,int); // 0x1402D3B50
// 0x1402D3DF0
void sub_00000001402D3DF0(Game* game,Unit* unit){if(!sub_0000000140227160(unit,0x100)&&sub_000000014022BB30(unit)){int value=sub_000000014020FB70(unit);if(sub_00000001402D3B50(game,unit,252,72,value))return;}if(unit&&unit->type==4){auto record=sub_0000000140214DE0(unit->version,unit->id);D2_ASSERT(record);if(record->stackable){int value=sub_000000014022B9A0(unit);sub_00000001402D3B50(game,unit,253,70,value);}}}
