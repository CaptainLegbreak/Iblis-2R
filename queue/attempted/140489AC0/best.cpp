// Non-original minimal record/data-table prefixes; zero and negative skill selectors follow the real accessor semantics.
#include "D2Assert.h"
struct Game{char p[0x106];unsigned char version;};struct Unit{int type,classId,id;};struct Owner;
struct Record_1401B7560{char p[0x110];short skill; signed char passive;char tail[0x1d9];};
struct D2DataTablesStrc{char p[0x1300];int skillCount;};struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_0000000140363C70(Owner*,int); // 0x0000000140363C70
// 0x0000000140489AC0
int sub_0000000140489AC0(Game* game,Owner* owner,Unit* target,int skill){auto record=sub_000000014006CD90(game->version,skill);if(!record)return 0;if(!record->skill)return 1;int classId;if(!target)classId=-1;else classId=target->classId;if(record->skill==(unsigned short)classId)return 0;int passive=record->passive;if(passive<0)return 1;auto version=game->version;D2_ASSERT(version>=1&&version<=3);if(passive>=g_aDataTables[version].pDataTables->skillCount)return 1;if(!owner)return 1;int id;if(!target)id=-1;else id=target->id;if(sub_0000000140363C70(owner,id)!=passive)return 1;return 0;}

