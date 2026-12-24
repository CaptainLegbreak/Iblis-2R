#include "D2Assert.h"
struct Unit{unsigned type;int classId;int id;unsigned mode;};struct Env{int base,period;};struct Act{void*data;Env*env;};struct Seed{unsigned low,high;};
struct Game{char gap[0x106];unsigned char version;char pad107[0x69];unsigned frame;char pad174[0x1c];Act**acts;char pad198[0x2038];Seed*control;};
struct ObjectRecord{char gap[0x98];unsigned frames[8];};struct Room;
ObjectRecord*ObjectRecordFor(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs actual consumed frame-array98 view of same168-byte objectrecord.
void ChangeMode(Unit*,int); // 0x0000000140238380
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs same complete eight modern object-event slots and ordinary Game/Unit identities.
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs same actual opaque Unit/Room identities, consumed Unit prefix only.
__forceinline unsigned Random(Seed*s){auto v=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(v>>32);s->low=(unsigned)v;return(unsigned)v;}
__forceinline int Period(Act*a){D2_ASSERT(a);auto env=a->env;if(!env)return 0;return env->period;}
// non-original: qualify the one existing mode read to retain the observed fullDWORD access, while enum comparisons consume low16. No added reads or originalvolatile claim.
__forceinline unsigned Mode(Unit*u){if(!u)return 0;return static_cast<const volatile unsigned&>(u->mode);}
__forceinline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
// Complete existing D2MOO ObjMode162 periodic source and validated eventtable8. Current source variant uses low32 random modulo and mode low16 enum, fullmodern event8slots. Actual GetRoom call remains (older D2MOO has it commented), unchanged real helper semantics.
// 0x000000014038CEF0
void OBJMODE_UpdatePeriodicAnimation(Game*g,Unit*u){unsigned short mode=0;if(u){mode=(unsigned short)Mode(u);if(u->classId==399){if(!mode||mode==2){Event(g,u,8,g->frame+Random(g->control)%250+25,nullptr,0,0,0);UNITS_GetRoom(u);ChangeMode(u,1);Event(g,u,1,(ObjectRecordFor(g->version,u->classId)->frames[1]>>8)+g->frame+1,nullptr,0,0,0);}return;}}int period=Period(g->acts[0]);if(period){if(period<=0||period>3){Event(g,u,8,g->frame+600,nullptr,0,0,0);}else{if(!mode){ChangeMode(u,1);Event(g,u,1,(ObjectRecordFor(g->version,ClassId(u))->frames[1]>>8)+g->frame+1,nullptr,0,0,0);}Event(g,u,8,g->frame+1000,nullptr,0,0,0);}}else{if(mode==2||mode==1)ChangeMode(u,0);Event(g,u,8,g->frame+1000,nullptr,0,0,0);}}
