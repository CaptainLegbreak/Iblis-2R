#include "D2Assert.h"
struct Unit {int type;unsigned id;char pad8[0x1b5];unsigned char version;};
struct Record_14025BCE0 {char pad[0x80];int normal,unique,exceptional,elite;char tail[0x1c0-0x90];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
// Actual verified26E470 item-code getter body, inlined here.
__forceinline int Code(Unit* u){D2_ASSERT(u);D2_ASSERT(u->type==4);auto record=sub_000000014025BCE0(u->version,u->id);if(!record)return 0;return record->normal;}
// 0x000000014041DE10
int sub_000000014041DE10(Unit* unit,int mode){if(!unit)return -1;auto id=unit->id;auto record=sub_000000014025BCE0(unit->version,id);if(!record)return -1;auto code=Code(unit);switch(mode){case 0:if(record->unique&&code==record->unique)return id;if(code==record->normal)return id;break;case 1:if(code==record->exceptional)return id;break;case 2:if(code==record->elite)return id;break;}return -1;}
