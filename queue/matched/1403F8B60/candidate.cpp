#include "D2Assert.h"
struct Stats{char pad[0x1c];int marker;char tail[0xb10];unsigned flags;};
struct D2UnitStrc{int type;char pad[0x84];Stats* stats;char pad2[0x58];int ownerType,ownerId;char pad3[0x38];unsigned flags;char tail[0x91];unsigned char version;};
struct D2GameStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
// iblis: differs Actual independently EQUAL submitted3772D0 returns D2UnitStrc* with game/type/id; older void(void*,int,int) caller declarations discarded the result.
struct Tables{char pad[0x2d0];int count;};
struct D2DataTablesSlotStrc{Tables* tables;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// iblis: differs Version table prefix count at2D0, shared tables have other layouts for other fields.
// 0x1403F8B60
int sub_00000001403F8B60(D2GameStrc* game,D2UnitStrc* unit,D2UnitStrc* target){int result=2;if(target&&unit&&(unit->flags&0x400)){auto owner=sub_00000001403772D0(game,unit->ownerType,unit->ownerId);if(owner&&target==owner){switch(owner->type){case 0:case 1:case 3:{unsigned char version=owner->version;D2_ASSERT(version>=1&&version<=3);if(g_aDataTables[version].tables->count>13&&owner->stats&&owner->stats->marker<0&&(owner->stats->flags&0x2000))result=0;}break;}}}return result;}
