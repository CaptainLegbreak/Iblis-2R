#include "D2Assert.h"
struct Game;
struct Unit{unsigned char reserved[0x124];unsigned flags;};
struct Game_140378920;
struct Unit_14027EC60;
struct Link_14027EC60;
void sub_0000000140378920(Game_140378920*,Unit*,int); // 0x0000000140378920
void sub_000000014027EC60(Unit_14027EC60*,Link_14027EC60*); // 0x000000014027EC60
void sub_0000000140377FF0(Unit*); // 0x0000000140377FF0
void sub_00000001403790D0(Game*,Unit*); // 0x00000001403790D0
void sub_0000000140379150(Game*,Unit*); // 0x0000000140379150
int sub_00000001403B2650(Game*,Unit*); // 0x00000001403B2650
// Full primary PlrModes.cpp1176 ID attack/cast/throw/kick/sequence start; validated StartID table controls.
// Explicit object-pointer views preserve verified weak Game/Unit/Link declaration names for the SAME actual game/unit/target objects.
// Source identity proves the target Link prefix is the Unit type/id pair, not a separate copied object; casts add no memory access/body/clobber claim.
// 0x0000000140383390
void sub_0000000140383390(Game*game,Unit*unit,int mode,Unit*target){
 sub_0000000140378920(reinterpret_cast<Game_140378920*>(game),unit,mode);
 D2_ASSERT(target);
 sub_000000014027EC60(reinterpret_cast<Unit_14027EC60*>(unit),reinterpret_cast<Link_14027EC60*>(target));
 sub_0000000140377FF0(unit);
 sub_00000001403790D0(game,unit);
 sub_0000000140379150(game,unit);
 if(unit)unit->flags&=~0x40u;
 // Actual primary entry is void; the established int StartUsedSkill result is intentionally discarded.
 sub_00000001403B2650(game,unit);
}
