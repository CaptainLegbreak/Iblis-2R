#include "D2Assert.h"
struct D2QuestDataStrc;struct D2UnitStrc;struct Path{unsigned short unused,x,unused4,y;};struct StaticPath32Prefix{char gap[0x10];int x,y;};struct D2UnitStrc{int type,index,id,mode;char gap10[0x28];union{Path*path;StaticPath32Prefix*fixed;};};struct RoomEx{char gap[0x50];unsigned flags;};struct Room{char gap[0x18];RoomEx*ex;};struct Control{D2QuestDataStrc*first;char gap8[0x24];unsigned char event;};struct D2GameStrc{char gap[0x104];unsigned char difficulty;char gap105[0x20d3];Control*control;};
struct D2QuestDataStrc{int id;char gap4[4];D2GameStrc*game;char gap10[3];unsigned char state;char gap14[8];unsigned char status;char gap1d[0x87];int drehyaState;char gapA8[0x50];int potions;char gapFC[0x14];int x,y;char gap118[8];unsigned char timerActive;char gap121[0x1cf];int filter;char gap2F4[0x1c];D2QuestDataStrc*next;};
// Labelled non-original unified quest physical prefix: actual D2R embeds A5Q3 data; not a claim about original inheritance. All named fields derive from the complete ordinary quest body.
struct Op{D2GameStrc*game;D2UnitStrc*object;D2UnitStrc*player;};struct Flags{unsigned char*data;};struct DeleteOptions{unsigned char output;bool flag;};
// Non-original opaque deletion context exposes only caller-initialized second byte=false; first byte is an output/opaque field and is never read here.
void* GetPlayerData(D2UnitStrc*); // 0x0000000140236970
D2UnitStrc* ITEMS_FindQuestItemInInventory(void*,unsigned,unsigned char); // 0x00000001402E4180
// iblis: differs actual item-pointer result/codebits preserve canonicalWin64 representation.
struct Unit;
void Scroll(void*,Unit*,Unit*,unsigned short); // 0x0000000140320080
struct Owner_1402C4E80;struct Unit_1402C4E80;
void* GetFlags(Owner_1402C4E80*,Unit_1402C4E80*); // 0x00000001402C4E80
struct Game;struct D2QuestEventStrc;
void QUESTS_DeleteItemEx(Game*,D2UnitStrc*,unsigned,D2QuestEventStrc*); // 0x000000014031BC90
// iblis: differs the same parameters, under the types this unit uses
struct Quest;
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
using Callback=int(*)(D2GameStrc*,D2UnitStrc*,void*);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,Callback); // 0x000000014032D5F0
int Status(D2GameStrc*,D2UnitStrc*); // 0x000000014033D940
int FX(D2GameStrc*,D2UnitStrc*); // 0x0000000140320170
// Opaque established quest FX iterator callback; its packet implementation is not reconstructed or inspected here.
struct Unit_14033EB00;
int PartyGoal(D2GameStrc*,Unit_14033EB00*); // 0x000000014033EB00
int Completion(D2GameStrc*,D2UnitStrc*); // 0x000000014033EB90
bool Spawn(D2GameStrc*,D2QuestDataStrc*); // 0x0000000140340660
// iblis: differs the same parameters, under the types this unit uses
void QUESTS_CreateTimer(D2QuestDataStrc*,bool(*)(D2GameStrc*,D2QuestDataStrc*),int); // 0x000000014031B570
Room* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
const unsigned g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x0000000141578EC0
inline int GetFlag(Flags*f,int q,int bit){D2_ASSERT(f);long long index=(long long)(q*16)+bit;return (f->data[index>>3]&g_dwBitMasks[index&7])!=0;}
inline void SetFlag(Flags*f,int q,int bit){D2_ASSERT(f);long long index=(long long)(q*16)+bit;f->data[index>>3]|=(unsigned char)g_dwBitMasks[index&7];}
inline D2QuestDataStrc* GetQuest(D2GameStrc*g){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==33)return q;return nullptr;}
inline D2GameStrc* GetQuestGame(D2QuestDataStrc*q){return q->game;}
inline D2UnitStrc* Potion(D2GameStrc*g,D2UnitStrc*u){auto d=g->difficulty;auto p=GetPlayerData(u);return ITEMS_FindQuestItemInInventory(p,0x20656369,d);}
inline void Iterate(D2QuestDataStrc*q,int state,Callback cb){q->state=(unsigned char)state;SUNIT_IterateUnitsOfType(q->game,0,nullptr,cb);}
inline void TriggerFX(D2GameStrc*g){g->control->event=16;SUNIT_IterateUnitsOfType(g,0,nullptr,(Callback)FX);}
// Complete primary QUESTS1950 wrapper only; no FX callback/packet body is part of this unit.
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
// Full primary a5q3.cpp519 + independently anchored operation67. Current ordinary engine requires quest33 registered, rejects active timer/objectmode, and returns handled1. Read-only successful potion result reused across pure flags lookup, retaining actual modern single lookup.
// 0x0000000140340810
int OBJECTS_OperateFunction67_FrozenAnya(Op*op,int operate){if(op->object&&op->object->mode)return 0;auto q=GetQuest(op->game);if(q->timerActive)return 0;if(!Potion(op->game,op->player)){Scroll(GetQuestGame(q),(Unit*)op->player,(Unit*)op->object,20131);if(q->state==1){q->status=0;Iterate(q,3,(Callback)Status);}return 1;}auto flags=(Flags*)GetFlags((Owner_1402C4E80*)op->game,(Unit_1402C4E80*)op->player);if(GetFlag(flags,q->filter,0)||GetFlag(flags,q->filter,1))return 0;--q->potions;DeleteOptions options;options.flag=false;QUESTS_DeleteItemEx((Game*)op->game,op->player,0x20656369,(D2QuestEventStrc*)&options);QUESTS_StateDebug_Inline((D2QuestDataStrc*)((Quest*)q), 5);q->drehyaState=1;SetFlag(flags,37,13);SetFlag(flags,37,1);q->status=0;Iterate(q,5,(Callback)Status);TriggerFX(q->game);SUNIT_IterateUnitsOfType(op->game,0,op->player,(Callback)PartyGoal);SUNIT_IterateUnitsOfType(op->game,0,op->player,(Callback)Completion);if(!q->timerActive){q->timerActive=1;q->x=X(op->object);q->y=Y(op->object);QUESTS_CreateTimer(q,Spawn,1);auto room=UNITS_GetRoom(op->object);if(room)room->ex->flags|=0x400000;}return 1;}
