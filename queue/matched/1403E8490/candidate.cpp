#include "D2Assert.h"
struct Unit{unsigned type;int classId,id;unsigned mode;};struct Quest;struct Room;
struct Control{Quest*first;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x2064];Control*control;};
struct Op{Game*game;Unit*object;Room*room;};
struct Ex{unsigned char pad20,timer,needSpawn,endGame;char gap24[2];unsigned char startInitialized;char gap27[1];int guid;unsigned char seals[5],spawned;char gap32[6];unsigned long long tick;char gap40[0x38];int bosses;};
struct Quest{int id,pad4;Game*game;char gap10[0x10];Ex ex;char gap80[0x290];Quest*next;};
__forceinline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}

using Timer=bool(*)(Game*,Quest*);
void QUESTS_CreateTimer(Quest*,Timer,int); // 0x000000014031B570
// iblis: differs equivalent actual game/quest prefix and canonical bool-returning three-slot timer contract.
bool SpawnDiablo(Game*,Quest*); // 0x00000001403E74E0
void KillMonsters(Game*,Ex*); // 0x00000001403E8030
// Full primarya4q2.cpp978 and948 establish ordinary Chaos Sanctuary cleanup and delayed Diablo spawn callback roles; both opaque unchanged.
__forceinline int Id(Unit*u){if(!u)return -1;return u->id;}
// 0x00000001403E8490
void OBJECTS_InitFunction55_DiabloStartPoint(Op*op){auto q=GetQuest(op->game,23);if(!q)return;auto ex=&q->ex;if(ex->spawned)return;ex->startInitialized=1;ex->guid=Id(op->object);for(int i=0;i<5;++i)if(!ex->seals[i])return;if(ex->bosses!=3)return;KillMonsters(op->game,ex);if(ex->timer)return;ex->tick=0;ex->needSpawn=1;ex->endGame=0;ex->timer=1;QUESTS_CreateTimer(q,SpawnDiablo,1);}

