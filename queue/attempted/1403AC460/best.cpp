#include "D2Assert.h"
struct Record_1400C5F30 { char aData[0x1CC]; };
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
void sub_0000000140281F10(void*,int,int,int,int,int); // 0x0000000140281F10
struct Game404CE0 { char p0[0x106];unsigned char version; char p107[0x69];int mode;char p174[0x19410-0x174];char context; };
struct Unit404CE0 { int type,id;char p8[0x124];int owner; };
struct Args404CE0 {int a,b,c;};
// 0x00000001403AC460
void sub_00000001403AC460(Game404CE0* game,Unit404CE0* unit,Args404CE0* args) {
 int id; if(!unit)id=-1;else id=unit->id; auto record=sub_00000001400C5F30(game->version,id);D2_ASSERT(record);
 if(record->aData[0x1B0] && args) {auto flag=(unsigned char)record->aData[0x1B1];auto mode=game->mode;int owner=-1;if(unit)owner=unit->owner;sub_0000000140281F10(&game->context,owner,args->c,args->a,mode,flag);}
}

