#include "D2Assert.h"
// True full primary ACT1Q2 MonsterKilled a1q2.cpp506 (source constants state4/timer15/global13); independently corroborated current GUID/flags/four callback flow.
struct D2GameStrc;struct D2UnitStrc{int type,classId,id;};struct D2QuestDataStrc;
struct BitBuffer{unsigned char*data;};struct QuestControl{char unknown[0xC];int bPickedSet;BitBuffer*flags;};
struct D2GameStrc{char unknown[0x21D8];QuestControl*control;};
struct D2QuestDataStrc{char unknown[8];D2GameStrc*game;char unknown10;unsigned char bNotIntro;char unknown12[0x20-0x12];unsigned char finished,unused21,killed,unused23;int unused24;int bloodravenId;char unknown2C[0x280-0x2C];void*callback2;char unknown288[0x2F0-0x288];int filter;};
struct D2QuestArgStrc{D2GameStrc*game;char unknown8[8];D2UnitStrc*target;};
using UnitCallback=int(*)(D2GameStrc*,D2UnitStrc*,void*);using QuestTimer=bool(*)(D2GameStrc*,D2QuestDataStrc*);
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,D2UnitStrc*,UnitCallback); // 0x14032D5F0
// iblis: differs full actual SUnit.cpp gameplay callback has unit/context parameters, older void majority is weak.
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
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, bool (*pfTimer)(D2GameStrc*, D2QuestDataStrc*), int nDelay);   // 0x000000014031B570
int ACT1Q2_UnitIterate_SetRewardPending(D2GameStrc*,D2UnitStrc*,void*); // 0x1403C9680
int PartyGoal(D2GameStrc*,D2UnitStrc*); // 0x1403C99C0
int Completion(D2GameStrc*,D2UnitStrc*); // 0x1403C98D0
int Sound(D2GameStrc*,D2UnitStrc*); // 0x1403C9930
bool Timer(D2GameStrc*,D2QuestDataStrc*); // 0x1403C9650
// iblis: differs actual verified Game/Quest source prefix aliases; bool return retained.
const unsigned masks[32]={0x00000001u,0x00000002u,0x00000004u,0x00000008u,0x00000010u,0x00000020u,0x00000040u,0x00000080u,0x00000100u,0x00000200u,0x00000400u,0x00000800u,0x00001000u,0x00002000u,0x00004000u,0x00008000u,0x00010000u,0x00020000u,0x00040000u,0x00080000u,0x00100000u,0x00200000u,0x00400000u,0x00800000u,0x01000000u,0x02000000u,0x04000000u,0x08000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x141578EC0
// Actual QuestRecord.cpp27/Fog BitManip.cpp132 byte-mask table source layer.
// Non-original x64 widened address-index view preserves the observed signed64 byte index after the real int quest*16 calculation.
inline void QuestSet(BitBuffer*flags,int quest,int state){D2_ASSERT(flags);unsigned char*buffer=flags->data;const long long bit=(long long)(quest*16)+state;buffer[bit>>3]|=masks[bit&7];}
struct D2Act1Quest2Strc{unsigned char finished,unused21,killed,unused23;int unused24;int bloodravenId;};
inline void SetGlobalState(D2GameStrc*g,int quest,int state){D2_ASSERT(g->control->bPickedSet);QuestSet(g->control->flags,quest,state);}
// Non-original generic callback pointer views retain true two-formal callbacks rather than inventing a context formal.
// 0x1403C9A50
void ACT1Q2_Callback08_MonsterKilled(D2QuestDataStrc*q,D2QuestArgStrc*e){
 D2Act1Quest2Strc*ex=reinterpret_cast<D2Act1Quest2Strc*>(&q->finished);
 if(q->bNotIntro){
 QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(q->game),"killed boss for quest");
 QUESTS_SetState_Inline(q,4);
 ex->unused21=1;ex->killed=1;
 ex->bloodravenId=!e->target?-1:e->target->id;
 SUNIT_IterateUnitsOfType(e->game,0,e->target,ACT1Q2_UnitIterate_SetRewardPending);
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(PartyGoal));
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(Completion));
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(Sound));
 QUESTS_CreateTimer(q,Timer,15);q->callback2=nullptr;ex->finished=1;ex->unused24=1;
 SetGlobalState(e->game,q->filter,13);
 }
}
