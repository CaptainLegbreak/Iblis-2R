#include "D2Assert.h"
// Full primary ACT5Q4 MonsterKilled a5q4.cpp608 + supported93847unpaired54DF80; all rare current quest38/global13/effect17/timer8 flow corroborates identity.
struct D2UnitStrc;struct D2ActiveRoomStrc;struct D2QuestDataStrc;
struct BitBuffer{unsigned char*data;};
struct QuestControl{char unknown[0xC];int bPickedSet;BitBuffer*flags;char unknown18[0x2C-0x18];unsigned char event;};
struct D2GameStrc{char unknown[0x21D8];QuestControl*control;};
struct D2Act5Quest4Strc{char unknown[0x85];unsigned char timer;char unknown86[0x90-0x86];D2ActiveRoomStrc*room;};
struct D2QuestDataStrc{char unknown[8];D2GameStrc*game;char unknown10;unsigned char bNotIntro;char unknown12[0x20-0x12];D2Act5Quest4Strc data;};
struct D2QuestArgStrc{D2GameStrc*game;char unknown8[8];D2UnitStrc*target;};
using UnitCallback=int(*)(D2GameStrc*,D2UnitStrc*,void*);
using QuestTimer=bool(*)(D2GameStrc*,D2QuestDataStrc*);
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,D2UnitStrc*,UnitCallback); // 0x14032D5F0
// iblis: differs actual source SUnit.cpp three-formal gameplay callback interface; old majority void callback loses its real unit/context parameters.
int RewardPending(D2GameStrc*,D2UnitStrc*,void*); // 0x140341330
struct Unit_140341520;
int PartyGoal(D2GameStrc*,Unit_140341520*); // 0x140341520
int Complete(D2GameStrc*,D2UnitStrc*); // 0x1403415B0
int AttachSound(D2GameStrc*,D2UnitStrc*); // 0x140341620
int QuestFX(D2GameStrc*,D2UnitStrc*); // 0x140320170
// Existing known gameplay FX callback stays opaque; no packet/body inspection or reconstruction.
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
// iblis: differs same actual Quest object, source-supported prefix view only.
void QUESTS_CreateTimer(D2QuestDataStrc*,QuestTimer,int); // 0x14031B570
bool TimerStatus(D2GameStrc*,D2QuestDataStrc*); // 0x1403416B0
// iblis: differs source prefixes denote same actual Game/Quest; true verified timer bool return retained.
const unsigned masks[32]={0x00000001u,0x00000002u,0x00000004u,0x00000008u,0x00000010u,0x00000020u,0x00000040u,0x00000080u,0x00000100u,0x00000200u,0x00000400u,0x00000800u,0x00001000u,0x00002000u,0x00004000u,0x00008000u,0x00010000u,0x00020000u,0x00040000u,0x00080000u,0x00100000u,0x00200000u,0x00400000u,0x00800000u,0x01000000u,0x02000000u,0x04000000u,0x08000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x140165ABB0
// Actual QuestRecord.cpp27/Fog BitManip.cpp132 byte-mask table source layer.
// Non-original x64 widened address-index view preserves the observed signed64 byte index after the real int quest*16 calculation.
inline void BitSet(unsigned char*buffer,long long bit){buffer[bit>>3]|=static_cast<unsigned char>(masks[bit&7]);}
inline void SetGlobalState(D2GameStrc*g,int quest,int state){D2_ASSERT(g->control->bPickedSet);auto flags=g->control->flags;D2_ASSERT(flags);long long bit=(long long)(quest*16)+state;BitSet(flags->data,bit);}
// Actual QUESTS.CPP1950 wrapper; callback remains opaque, only ordinary quest event publication modeled.
inline void TriggerFX(D2GameStrc*g,unsigned char event){g->control->event=event;SUNIT_IterateUnitsOfType(g,0,nullptr,reinterpret_cast<UnitCallback>(QuestFX));}
// Non-original generic callback ABI views retain true narrower callback declarations; no invented formals.
// 0x140341700
void ACT5Q4_Callback08_MonsterKilled(D2QuestDataStrc*q,D2QuestArgStrc*e){
 if(!q->bNotIntro)return;
 auto room=UNITS_GetRoom(e->target);if(!room)return;
 auto ex=&q->data;ex->room=room;
 SUNIT_IterateUnitsOfType(q->game,0,nullptr,RewardPending);
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(PartyGoal));
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(Complete));
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(AttachSound));
 SetGlobalState(q->game,38,13);TriggerFX(q->game,17);QUESTS_StateDebug_Inline(q,4);
 if(!ex->timer){ex->timer=1;QUESTS_CreateTimer(q,TimerStatus,8);}
}
