#include "D2Assert.h"
struct Player3189E0{char p0[0xC4];int secondaryType,primaryType,secondaryId,primaryId;};
struct Unit3189E0{int type;char p4[0xC];Player3189E0* player;};
struct Entry_14024AAB0;struct Game_14024AAB0;
Entry_14024AAB0* sub_0000000140248AB0(Unit3189E0*,int,int); // 0x0000000140248AB0
bool sub_000000014024AAB0(Game_14024AAB0*,Entry_14024AAB0*); // 0x000000014024AAB0
void sub_0000000140368060(Unit3189E0*,int,int,int); // 0x0000000140368060
// Non-original live player/unit prefixes; two selected-skill pairs atC4/CC andC8/D0.
// 0x00000001402CFA40
void sub_00000001402CFA40(Unit3189E0* unit,int primary,Entry_14024AAB0* excluded){if(!unit)return;if(excluded){int type,id;if(primary){if(unit->type==0){auto player=unit->player;D2_ASSERT(player);type=player->primaryType;id=player->primaryId;}else{type=0;id=-1;}}else{if(unit->type==0){auto player=unit->player;D2_ASSERT(player);type=player->secondaryType;id=player->secondaryId;}else{type=0;id=-1;}}auto entry=sub_0000000140248AB0(unit,type,id);if(entry&&entry!=excluded&&sub_000000014024AAB0((Game_14024AAB0*)unit,entry))sub_0000000140368060(unit,primary,type,id);}}
