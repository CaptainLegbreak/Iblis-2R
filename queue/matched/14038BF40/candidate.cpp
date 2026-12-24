#include "D2Assert.h"
struct Game;struct Skill{char p[0x14];unsigned flags;};struct Skills{char p[0x18];Skill* used;};
struct Unit{char p[0x6A];unsigned char action;char p6B[0x95];Skills* skills;char p108[0x1C];unsigned flags,flagsEx;};
void sub_0000000140389540(Game*,Unit*); // 0x0000000140389540
void sub_000000014032D070(Game*,Unit*); // 0x000000014032D070
// iblis: differs equivalent source-local Game/Unit pointer views, canonical ordinary ValidateTarget2-slot ABI.
int sub_000000014032D160(Game*,Unit*); // 0x000000014032D160
int sub_0000000140366EF0(Game*,Unit*); // 0x0000000140366EF0
void sub_0000000140238840(Unit*,float); // 0x0000000140238840
// Non-original truth-value view preserves the actual end-of-cycle bit for the sole conditional consumer; no helper API equality claim.
inline unsigned Finished(Unit*u){D2_ASSERT(u);return u->flagsEx&0x8000000;}
inline Skill* Used(Unit*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
inline unsigned Flags(Skill*s){if(s)return s->flags;return 0;}
inline void Flags(Skill*s,unsigned f){D2_ASSERT(s);s->flags=f;}
// Complete primary MonsterMode.cpp2193; actual modern finish flag and float animation step preserve all ordinary source operations.
// 0x000000014038BF40
int sub_000000014038BF40(Game*game,Unit*unit){
 if(Finished(unit)){sub_0000000140389540(game,unit);return 2;}
 auto skill=Used(unit);const unsigned flags=Flags(skill);int check=1;
 if(flags&1){sub_000000014032D070(game,unit);if(sub_000000014032D160(game,unit)==2){Flags(skill,flags|2);sub_0000000140366EF0(game,unit);check=0;}}
 const int action=unit->action;
 if(action==4||check&&!(unit->flags&0x40)&&(action==1||action==2))sub_0000000140366EF0(game,unit);
 sub_0000000140238840(unit,1.0f);return 1;
}
