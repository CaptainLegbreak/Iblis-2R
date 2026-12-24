// Complete UnitSnd1033 UpdateUnitSound,432 GetModeSound and1371 hit/tick hierarchy.
#include "D2Assert.h"
struct Unit{char p0[0xC8];unsigned sfxTicks;char pCC[0x44];int lastHitClass;};
struct Conversion{unsigned char mode,target;char p2[2];int skill;};
struct Sounds{char p0[0x7C];Conversion conversion[3];};
struct Clock{char p0[0x14];unsigned tick;};
extern Clock* g_0000000141D22448; // 0x141D22448
extern unsigned g_0000000141C7D280; // 0x141C7D280
extern unsigned char g_0000000141C79046; // 0x141C79046
int sub_000000014011BA40(Unit*); // 0x14011BA40
int sub_000000014011B9D0(Unit*); // 0x14011B9D0
int sub_000000014011BAA0(Unit*); // 0x14011BAA0
Sounds* sub_000000014011BB00(Unit*); // 0x14011BB00
void sub_000000014011D800(Unit*,int,int); // 0x14011D800
void sub_000000014011DAA0(Unit*,int); // 0x14011DAA0
void sub_000000014011DDF0(Unit*,int); // 0x14011DDF0
void sub_000000014011D040(Unit*); // 0x14011D040
void sub_00000001400F0180(int,void*,void*,void*,bool); // 0x1400F0180
inline unsigned Tick(){return g_0000000141D22448->tick;}
inline int ModeSound(Unit*u,int mode){D2_ASSERT(u);int sound=0;switch(mode&15){case 1:case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:sound=0x18E;break;case 10:case 11:sound=0x191;break;}return sound;}
inline void HitClass(Unit*u){D2_ASSERT(u);int sound=ModeSound(u,u->lastHitClass);sub_00000001400F0180(sound,u,0,0,false);u->sfxTicks=Tick();g_0000000141C7D280=Tick();}
// 0x14011DF10
void sub_000000014011DF10(Unit*u,int mode,int given){int attackMode;int type=sub_000000014011BA40(u);int classId=sub_000000014011B9D0(u);if(!given)mode=sub_000000014011BAA0(u);
if(type==0){switch(static_cast<unsigned>(mode)){case 15:if(classId==4){attackMode=15;goto attack;}break;case 16:if(classId==6){attackMode=16;goto attack;}break;case 9:HitClass(u);break;case 12:if(classId==6)sub_00000001400F0180(255,u,reinterpret_cast<void*>(4),0,false);else sub_00000001400F0180(255,u,0,0,false);break;case 7:case 8:attackMode=mode;goto attack;case 0:case 4:case 19:sub_000000014011DAA0(u,mode);break;}}
else if(type==1){Sounds*r=sub_000000014011BB00(u);if(!r)return;if(mode==r->conversion[0].mode&&r->conversion[0].skill<0)mode=r->conversion[0].target;if(mode==r->conversion[1].mode&&r->conversion[1].skill<0)mode=r->conversion[1].target;if(mode==r->conversion[2].mode&&r->conversion[2].skill<0)mode=r->conversion[2].target;
switch(static_cast<unsigned>(mode)){case 4:case 5:if(g_0000000141C79046)return;attackMode=mode;goto attack;case 0:case 3:case 13:sub_000000014011DAA0(u,mode);break;case 8:case 9:case 10:case 11:sub_000000014011DDF0(u,mode);break;case 12:sub_000000014011D040(u);break;}}
return;
attack:sub_000000014011D800(u,attackMode,1);
}

