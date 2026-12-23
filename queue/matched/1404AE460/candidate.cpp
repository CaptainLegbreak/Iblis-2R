#include "D2Assert.h"
struct Record_14006CAE0{char pad[0x32];short base;};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
struct Unit{int type,id;char pad[4];int mode;char pad2[0x1ad];unsigned char version;};
int sub_0000000140255080(Unit*); // 0x140255080
struct Game{char pad[0x106];unsigned char version;};
struct Count{char pad[0x34];int value;};
struct Tables{char pad[0xf98];int count;};
struct D2DataTablesSlotStrc{Tables* tables;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// iblis: differs Observed monster-record count atF98 in version table prefix.
inline int GetBaseId(Game* game,Unit* unit){int id=unit->id;auto record=sub_000000014006CAE0(unit->version,id);if(record)id=record->base;if(id>=0){unsigned char version=game->version;D2_ASSERT(version>=1&&version<=3);if(id<g_aDataTables[version].tables->count)return id;}return -1;}
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param2_1404AE460 { Unit* value; };
// 0x1404AE460
int sub_00000001404AE460(Game* game, Unit* self, Param2_1404AE460 unit_p, Count* count){ Unit* unit = unit_p.value;if(self==unit||!unit||unit->type!=1||unit->mode==0||unit->mode==12)return 0;int id=GetBaseId(game,unit);switch((short)id){case 453:case 461:if(!sub_0000000140255080(unit))++count->value;break;}return 0;}
