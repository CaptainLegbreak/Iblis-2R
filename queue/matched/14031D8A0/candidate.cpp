#include "D2Assert.h"
struct ItemData{char pad[0x18];unsigned flags;};
struct Unit{int type;unsigned id;char pad[8];ItemData* item;char tail[0x1a5];unsigned char version;};
struct Game;
struct Record_14025BCE0{char pad[0x142];unsigned char stackable;};
// Actual verified item flag leaf, kept private/noinline so caller IPRA can see its real preserved RCX.
namespace {
__declspec(noinline)
// 0x14026E0A0
unsigned sub_000000014026E0A0(Unit* unit,unsigned mask)
// iblis: differs same initialized unit/item prefix as canonical D2UnitStrc; actual independently EQUAL body preserved.
{if(unit&&unit->type==4&&unit->item)return unit->item->flags&mask;return 0;}
}
int sub_0000000140272840(Unit*); // 0x140272840
int sub_0000000140256330(Unit*); // 0x140256330
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x14025BCE0
int sub_00000001402726B0(Unit*); // 0x1402726B0
int sub_000000014031D600(Game*,Unit*,int,int,int); // 0x14031D600
// 0x14031D8A0
void sub_000000014031D8A0(Game* game,Unit* unit){if(!sub_000000014026E0A0(unit,0x100)&&sub_0000000140272840(unit)){int value=sub_0000000140256330(unit);if(sub_000000014031D600(game,unit,252,72,value))return;}if(unit&&unit->type==4){auto record=sub_000000014025BCE0(unit->version,unit->id);D2_ASSERT(record);if(record->stackable){int value=sub_00000001402726B0(unit);sub_000000014031D600(game,unit,253,70,value);}}}
