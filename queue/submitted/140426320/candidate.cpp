#include "D2Assert.h"
struct Unit{unsigned type,classId;int id;unsigned mode;};struct Quest;struct Room;
struct Control{Quest*first;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x2064];Control*control;};
struct Op{Game*game;Unit*object;Room*room;};
struct Quest{int id,pad4;Game*game;unsigned char act,notIntro;char gap12[0x4e];int alphaGuid;unsigned char timer,portal;char gap66[6];unsigned char stonesActive,activate;char gap6E[2];unsigned char completed;char gap71[0xc];unsigned char stoneActive[5];char gap82[0x28e];Quest*next;};
__forceinline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}

using Timer=bool(*)(Game*,Quest*);
void QUESTS_CreateTimer(Quest*,Timer,int); // 0x00000001403669E0
// iblis: differs equivalent actual game/quest prefix and canonical bool-returning three-slot timer contract.
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
// iblis: differs equivalent actual Unit prefix, complete two-slot gameplay mode setter.
bool OpenPortal(Game*,Quest*); // 0x0000000140425460
// Complete primary ACT1Q4_OpenPortalToTristram role and exact existing callback reference, body opaque unchanged.
__forceinline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
__forceinline int Id(Unit*u){if(!u)return -1;return u->id;}
// Full primarya1q4.cpp1346, named init table6 independently anchored by27/16/54 controls. No unknown helper bodies.
// 0x0000000140426320
void OBJECTS_InitFunction06_CairnStone(Op*op){auto q=GetQuest(op->game,4);if(q){auto object=op->object;int classId=-1;if(object)classId=object->classId;if(q->notIntro&&!q->stonesActive){if(q->activate){UNITS_ChangeAnimMode(object,2);}else if(q->completed){UNITS_ChangeAnimMode(object,2);}else{int index=classId-17;if(q->stoneActive[index]==1){q->stoneActive[index]=0;UNITS_ChangeAnimMode(op->object,0);}}return;}q->stonesActive=0;if(!q->portal&&classId==17){q->alphaGuid=Id(op->object);if(!q->timer){q->timer=1;QUESTS_CreateTimer(q,OpenPortal,1);}}UNITS_ChangeAnimMode(op->object,2);}else{if(op->object&&op->object->mode==2)return;UNITS_ChangeAnimMode(op->object,2);}}



