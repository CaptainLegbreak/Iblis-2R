// Source by chat 2r-lanes0709-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
struct Pet {int unknown,id,x,y,z;char pad14[4];Pet* next;};
struct Record_140316D60 {Pet* first;char tail[24];};
Record_140316D60* sub_0000000140316D60(unsigned char,Record_140316D60**,int); // 0x0000000140316D60
struct Player {char pad[0x98];Record_140316D60** records;};
struct Unit {int type;char pad4[12];Player* player;char pad18[0x1a5];unsigned char version;};
struct Info {int x,y,z;};
// 0x0000000140318830
void sub_0000000140318830(Unit* unit,void*,int id,const Info* info){D2_ASSERT(unit);D2_ASSERT(unit->type==0);auto records=unit->player->records;if(!records)return;auto record=sub_0000000140316D60(unit->version,records,7);if(!record)return;for(auto pet=record->first;pet;pet=pet->next){if(pet->id==id){pet->x=info->x;pet->y=info->y;pet->z=info->z;}}}
