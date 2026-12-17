#include "D2Assert.h"
struct Player3189E0{char p0[0xC4];int secondaryType,primaryType,secondaryId,primaryId;};
struct Unit3189E0{int type;char p4[0xC];Player3189E0* player;};
struct Entry_140291B00;struct Game_140291B00;
Entry_140291B00* sub_000000014028FAC0(Unit3189E0*,int,int); // 0x000000014028FAC0
bool sub_0000000140291B00(Game_140291B00*,Entry_140291B00*); // 0x0000000140291B00
void sub_00000001403B3D90(Unit3189E0*,int,int,int); // 0x00000001403B3D90
// Non-original live player/unit prefixes; two selected-skill pairs atC4/CC andC8/D0.
// 0x00000001403189E0
void sub_00000001403189E0(Unit3189E0* unit,int primary,Entry_140291B00* excluded){if(!unit)return;if(excluded){int type,id;if(primary){if(unit->type==0){auto player=unit->player;D2_ASSERT(player);type=player->primaryType;id=player->primaryId;}else{type=0;id=-1;}}else{if(unit->type==0){auto player=unit->player;D2_ASSERT(player);type=player->secondaryType;id=player->secondaryId;}else{type=0;id=-1;}}auto entry=sub_000000014028FAC0(unit,type,id);if(entry&&entry!=excluded&&sub_0000000140291B00((Game_140291B00*)unit,entry))sub_00000001403B3D90(unit,primary,type,id);}}
