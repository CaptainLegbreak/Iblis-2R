#include "D2Assert.h"
struct Record_1401B7560{char pad[0xa0];short group;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs Actual submitted006CD90 returns Record_1401B7560*, prior void* declarations use untyped record views.
struct SkillRecord{short id;};
struct Skill{SkillRecord* record;char pad[0x1c];unsigned char active;};
struct Skills{char pad[0x18];Skill* active;};
struct D2UnitStrc{char pad[0x100];Skills* skills;};
struct Game{char pad[0x106];unsigned char version;};
struct Tables{char pad[0x2d0];int count;};
struct D2DataTablesSlotStrc{Tables* tables;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// iblis: differs Observed record-count prefix2D0.
unsigned sub_000000014029D380(D2UnitStrc*,int); // 0x14029D380
// iblis: differs Actual independently EQUAL submitted29D380 returns unsigned; prior int declarations consume only its truth value, as does this caller.
// 0x1404680D0
int sub_00000001404680D0(Game* game,D2UnitStrc* unit,int id){auto record=sub_000000014006CD90(game->version,id);if(!record)return 0;D2_ASSERT(unit);if(!unit->skills)return 0;auto skill=unit->skills->active;if(!skill||skill->record->id!=id)return 0;skill->active=0;short group=record->group;if(group>=0){unsigned char version=game->version;D2_ASSERT(version>=1&&version<=3);if(group<g_aDataTables[version].tables->count){if(!sub_000000014029D380(unit,group))return 0;}}return 1;}
