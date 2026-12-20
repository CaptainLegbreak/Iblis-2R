// Complete UnitSnd1033 UpdateUnitSound,432 GetModeSound and1371 hit/tick hierarchy.
#include "D2Assert.h"
struct Unit{char p0[0xC8];unsigned sfxTicks;char pCC[0x44];int lastHitClass;};
struct Conversion{unsigned char mode,target;char p2[2];int skill;};
struct Sounds{char p0[0x7C];Conversion conversion[3];};
struct Clock{char p0[0x14];unsigned tick;};
extern Clock* g_0000000141E11688; // 0x141E11688
extern unsigned g_0000000141D6C36C; // 0x141D6C36C
extern unsigned char g_0000000141D6826A; // 0x141D6826A
int sub_0000000140140E60(Unit*); // 0x140140E60
int sub_0000000140140DF0(Unit*); // 0x140140DF0
int sub_0000000140140EC0(Unit*); // 0x140140EC0
Sounds* sub_0000000140140F20(Unit*); // 0x140140F20
void sub_0000000140142C20(Unit*,int,int); // 0x140142C20
void sub_0000000140142EC0(Unit*,int); // 0x140142EC0
void sub_0000000140143210(Unit*,int); // 0x140143210
void sub_0000000140142460(Unit*); // 0x140142460
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
inline unsigned Tick(){return g_0000000141E11688->tick;}
inline int ModeSound(Unit*u,int mode){D2_ASSERT(u);int sound=0;switch(mode&15){case 1:case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:sound=0x18E;break;case 10:case 11:sound=0x191;break;}return sound;}
inline void HitClass(Unit*u){D2_ASSERT(u);int sound=ModeSound(u,u->lastHitClass);sub_000000014010F530(sound,u,0,0,false);u->sfxTicks=Tick();g_0000000141D6C36C=Tick();}
// 0x140143330
void sub_0000000140143330(Unit*u,int mode,int given){int attackMode;int type=sub_0000000140140E60(u);int classId=sub_0000000140140DF0(u);if(!given)mode=sub_0000000140140EC0(u);
if(type==0){switch(static_cast<unsigned>(mode)){case 15:if(classId==4){attackMode=15;goto attack;}break;case 16:if(classId==6){attackMode=16;goto attack;}break;case 9:HitClass(u);break;case 12:if(classId==6)sub_000000014010F530(255,u,reinterpret_cast<void*>(4),0,false);else sub_000000014010F530(255,u,0,0,false);break;case 7:case 8:attackMode=mode;goto attack;case 0:case 4:case 19:sub_0000000140142EC0(u,mode);break;}}
else if(type==1){Sounds*r=sub_0000000140140F20(u);if(!r)return;if(mode==r->conversion[0].mode&&r->conversion[0].skill<0)mode=r->conversion[0].target;if(mode==r->conversion[1].mode&&r->conversion[1].skill<0)mode=r->conversion[1].target;if(mode==r->conversion[2].mode&&r->conversion[2].skill<0)mode=r->conversion[2].target;
switch(static_cast<unsigned>(mode)){case 4:case 5:if(g_0000000141D6826A)return;attackMode=mode;goto attack;case 0:case 3:case 13:sub_0000000140142EC0(u,mode);break;case 8:case 9:case 10:case 11:sub_0000000140143210(u,mode);break;case 12:sub_0000000140142460(u);break;}}
return;
attack:sub_0000000140142C20(u,attackMode,1);
}

