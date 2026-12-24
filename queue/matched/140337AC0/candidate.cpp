#include "D2Assert.h"
struct Game;
struct Unit{unsigned char reserved[0x124];unsigned flags;};
struct Game_14032D230;
struct Unit_140237D10;
struct Link_140237D10;
void sub_000000014032D230(Game_14032D230*,Unit*,int); // 0x000000014032D230
void sub_0000000140237D10(Unit_140237D10*,Link_140237D10*); // 0x0000000140237D10
void sub_000000014032C900(Unit*); // 0x000000014032C900
void sub_000000014032D9E0(Game*,Unit*); // 0x000000014032D9E0
void sub_000000014032DA60(Game*,Unit*); // 0x000000014032DA60
int sub_0000000140366920(Game*,Unit*); // 0x0000000140366920
// Full primary PlrModes.cpp1176 ID attack/cast/throw/kick/sequence start; validated StartID table controls.
// Explicit object-pointer views preserve verified weak Game/Unit/Link declaration names for the SAME actual game/unit/target objects.
// Source identity proves the target Link prefix is the Unit type/id pair, not a separate copied object; casts add no memory access/body/clobber claim.
// 0x0000000140337AC0
void sub_0000000140337AC0(Game*game,Unit*unit,int mode,Unit*target){
 sub_000000014032D230(reinterpret_cast<Game_14032D230*>(game),unit,mode);
 D2_ASSERT(target);
 sub_0000000140237D10(reinterpret_cast<Unit_140237D10*>(unit),reinterpret_cast<Link_140237D10*>(target));
 sub_000000014032C900(unit);
 sub_000000014032D9E0(game,unit);
 sub_000000014032DA60(game,unit);
 if(unit)unit->flags&=~0x40u;
 // Actual primary entry is void; the established int StartUsedSkill result is intentionally discarded.
 sub_0000000140366920(game,unit);
}
