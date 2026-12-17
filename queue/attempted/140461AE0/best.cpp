#include <cstring>
// Non-original minimal game/unit/table views of directly observed fields.
struct Unit{int type,id;};struct Game{char pad[0x106];unsigned char version;};struct Record_14006CAE0{char aData[0x1fc];};struct Record_1401B7560{char aData[0x2ec];};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
Unit* sub_0000000140365500(Game*,Unit*,int,int); // 0x0000000140365500
int sub_0000000140460530(Unit*,int); // 0x0000000140460530
int sub_0000000140256210(Unit*); // 0x0000000140256210
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// 0x0000000140461AE0
int sub_0000000140461AE0(Game* game,Unit* source,int value){if(source){auto unit=sub_0000000140365500(game,source,3,0);if(unit&&unit->type==1){int id=unit->id;const int required=290;/* non-original DWORD equality boundary retains the observed unspecialized row-id load. */if(memcmp(&id,&required,4))return value;if(value){auto monster=sub_000000014006CAE0(game->version,id);if(monster){short type=*(short*)(monster->aData+0x1c4);if(type>=0){auto record=sub_000000014006CD90(game->version,type);int percent=record?*(int*)(record->aData+0x1cc):0;return value-sub_0000000140460530(unit,percent*value/100);}}}else{sub_0000000140254410(unit,6,sub_0000000140256210(unit),0);}}}return value;}
