#include "D2Assert.h"
struct Game;struct Skill{char p[0x14];unsigned flags;};struct Skills{char p[0x18];Skill* used;};
struct Unit{int type,classId,id,mode;char p10[0x3C];int frame,frameRemainder;char p54[0xAC];Skills* skills;char p108[0x1C];unsigned flags,flagsEx;};
void sub_0000000140378760(Game*,Unit*); // 0x0000000140378760
// iblis: differs equivalent source-local Game/Unit pointer views, canonical ordinary ValidateTarget2-slot ABI.
int sub_0000000140378850(Game*,Unit*); // 0x0000000140378850
int sub_00000001403B2C20(Game*,Unit*); // 0x00000001403B2C20
inline Skill* Used(Unit*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
inline unsigned Flags(Skill*s){if(s)return s->flags;return 0;}
inline void Flags(Skill*s,unsigned f){D2_ASSERT(s);s->flags=f;}
inline int Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:if(u->flagsEx&0x4000000)return true;return false;}}
// Starts the unit's sequence frame (the low byte kept, the given frame in the high bits) and, when its skill is
// active, runs the skill's start checks; returns 2 when there is no skill or the unit is dead, else 1.
// 0x0000000140383EB0
int sub_0000000140383EB0(Game*game,Unit*unit,int action,int frame){
 auto skill=Used(unit);if(!skill)return 2;
 frame<<=8;int value=(unsigned char)unit->frame+frame;unit->frame=value;unit->frameRemainder=value;
 const unsigned flags=Flags(skill);int check=1;
 if(flags&1){sub_0000000140378760(game,unit);if(sub_0000000140378850(game,unit)==2){Flags(skill,flags|2);check=0;}}
 if(!check||!(unit->flags&0x40)&&(action==1||action==2))sub_00000001403B2C20(game,unit);
 if(Dead(unit))return 2;return 1;
}
