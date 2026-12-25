// Ordinary quest-object init from anchored OBJECT_INIT table and complete primary sources.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;char u10[0x114];unsigned flags;};
struct Game;struct Seed{unsigned low,high;};
struct Quest{int id;int unknown4;Game*game;unsigned char p10,notIntro,active,lastState,state;char u15[7];unsigned char status;char u1D[3];char ex[0x2F0];Quest*prev;};
struct Control{Quest*last;char u8[0x1C];Seed seed;};
struct Game{char u0[0x106];unsigned char version;char u107[0x20D1];Control*control;};
struct Init{Game*game;D2UnitStrc*object;D2ActiveRoomStrc*room;Seed*seed;char u20[8];int x,y;};
using Iterate=int(*)(Game*,D2UnitStrc*,void*);
void SUNIT_IterateUnitsOfType(Game*,int,void*,Iterate); // 0x000000014032D5F0
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
struct Coord{int x,y;};
struct CagedQuest{int id;int unknown4;Game*game;unsigned char p10,notIntro,active,lastState,state;char u15[7];unsigned char status;char u1D[0x89];unsigned char spawned[3];char uA9[3];Coord coords[3];int spawnedTotal,killed;char uCC[4];int guids[3][5];char u10C[0x22];unsigned char portalAttempted[3];};
struct SpawnArgs_1403E4640{void*game;D2ActiveRoomStrc*room;void*owner;int id,enabled,zero,x,y,value;unsigned short flags;unsigned short unknown;unsigned unknown2;void*extra=nullptr;};
void* sub_00000001403E3D80(SpawnArgs_1403E4640*); // 0x00000001403E3D80
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(Quest* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
int sub_000000014031A9D0(Game*,D2UnitStrc*,int); // 0x000000014031A9D0
int CagedStatus(Game*,D2UnitStrc*,void*); // 0x000000014033ACA0
__forceinline D2UnitStrc* Spawn(Game*g,D2ActiveRoomStrc*r,int x,int y){SpawnArgs_1403E4640 a;a.zero=0;a.id=534;a.enabled=1;a.room=r;a.game=g;a.value=5;a.owner=nullptr;a.flags=0;a.x=x;a.y=y;return (D2UnitStrc*)sub_00000001403E3D80(&a);}
__forceinline int SpawnCaged(CagedQuest*q,Init*op,int slot){if(!q||!q->notIntro)return 0;int spawned=0;{for(int i=0;i<25;++i){auto unit=Spawn(q->game,op->room,op->x,op->y);if(unit){unit->flags|=0x3000000;q->guids[slot][spawned]=unit->id;++spawned;sub_000000014031A9D0(q->game,unit,32);if(spawned>=5)break;}}}return spawned;}
// 0x000000014033CFF0
void sub_000000014033CFF0(Init*op){
 auto q=(CagedQuest*)FindQuest(op->game,32);if(!q->notIntro)return;
 if(q->state<2)QUESTS_SetState_Inline((Quest*)q,2);
 if(!q->lastState && q->killed<5){q->status=0;q->lastState=1;SUNIT_IterateUnitsOfType(q->game,0,nullptr,CagedStatus);}
 for(int slot=0;slot<3;++slot){if(!q->spawned[slot]){for(int i=0;i<slot;++i)if(q->coords[i].x==op->x && q->coords[i].y==op->y)return;
 q->coords[slot].x=op->x;q->coords[slot].y=op->y;q->spawnedTotal+=SpawnCaged(q,op,slot);q->spawned[slot]=1;q->portalAttempted[slot]=0;return;}}
}
