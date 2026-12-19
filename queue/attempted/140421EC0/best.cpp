#include "D2Assert.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// True full primary ACT1Q2 MonsterKilled a1q2.cpp506 (source constants state4/timer15/global13); independently corroborated current GUID/flags/four callback flow.
struct D2GameStrc;struct D2UnitStrc{int type,classId,id;};struct D2QuestDataStrc;
struct BitBuffer{unsigned char*data;};struct QuestControl{char unknown[0xC];int bPickedSet;BitBuffer*flags;};
struct D2GameStrc{char unknown[0x21D8];QuestControl*control;};
struct D2QuestDataStrc{char unknown[8];D2GameStrc*game;char unknown10;unsigned char bNotIntro;char unknown12[0x20-0x12];unsigned char finished,unused21,killed,unused23;int unused24;int bloodravenId;char unknown2C[0x280-0x2C];void*callback2;char unknown288[0x2F0-0x288];int filter;};
struct D2QuestArgStrc{D2GameStrc*game;char unknown8[8];D2UnitStrc*target;};
using UnitCallback=int(*)(D2GameStrc*,D2UnitStrc*,void*);using QuestTimer=bool(*)(D2GameStrc*,D2QuestDataStrc*);
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,D2UnitStrc*,UnitCallback); // 0x140378CE0
// iblis: differs full actual SUnit.cpp gameplay callback has unit/context parameters, older void majority is weak.
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x140367AF0
// iblis: differs actual ordinary Quest source-prefix view only.
void QUESTS_CreateTimer(D2QuestDataStrc*,QuestTimer,int); // 0x1403669E0
int RewardPending(D2GameStrc*,D2UnitStrc*,void*); // 0x140421AF0
int PartyGoal(D2GameStrc*,D2UnitStrc*); // 0x140421E30
int Completion(D2GameStrc*,D2UnitStrc*); // 0x140421D40
int Sound(D2GameStrc*,D2UnitStrc*); // 0x140421DA0
bool Timer(D2GameStrc*,D2QuestDataStrc*); // 0x140421AC0
// iblis: differs actual verified Game/Quest source prefix aliases; bool return retained.
void LogQuest(D2GameStrc*,const char*,int,int); // 0x14033F500
// Existing known ordinary debug reporter remains opaque, no downstream body work.
extern int g_debug; // 0x141D70684
const unsigned masks[32]={0x00000001u,0x00000002u,0x00000004u,0x00000008u,0x00000010u,0x00000020u,0x00000040u,0x00000080u,0x00000100u,0x00000200u,0x00000400u,0x00000800u,0x00001000u,0x00002000u,0x00004000u,0x00008000u,0x00010000u,0x00020000u,0x00040000u,0x00080000u,0x00100000u,0x00200000u,0x00400000u,0x00800000u,0x01000000u,0x02000000u,0x04000000u,0x08000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x140165ABB0
// Actual QuestRecord.cpp27/Fog BitManip.cpp132 byte-mask table source layer.
// Non-original explicit destination-byte advance retains the actual address update phase before table mask access.
// Non-original x64 widened address-index view preserves the observed signed64 byte index after the real int quest*16 calculation.
inline void BitSet(unsigned char*buffer,long long bit){buffer+=bit>>3;const unsigned char value=static_cast<unsigned char>(masks[bit&7]);*buffer|=value;}
// Full actual QuestRecord.cpp27 wrapper retained separately before the global-state wrapper.
__forceinline void QuestSet(BitBuffer*flags,int quest,int state){D2_ASSERT(flags);BitSet(flags->data,(long long)(quest*16)+state);}
inline void SetGlobalState(D2GameStrc*g,int quest,int state){D2_ASSERT(g->control->bPickedSet);QuestSet(g->control->flags,quest,state);}
// Non-original generic callback pointer views retain true two-formal callbacks rather than inventing a context formal.
// 0x140421EC0
void ACT1Q2_Callback08_MonsterKilled(D2QuestDataStrc*q,D2QuestArgStrc*e){
 if(q->bNotIntro){
 if(g_debug)LogQuest(q->game,"killed boss for quest",21,4);
 QUESTS_StateDebug(q,4);
 q->unused21=1;q->killed=1;
 q->bloodravenId=!e->target?-1:e->target->id;
 SUNIT_IterateUnitsOfType(e->game,0,e->target,RewardPending);
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(PartyGoal));
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(Completion));
 SUNIT_IterateUnitsOfType(e->game,0,e->target,reinterpret_cast<UnitCallback>(Sound));
 QUESTS_CreateTimer(q,Timer,15);q->callback2=nullptr;q->finished=1;q->unused24=1;
 // non-original: compiler memory boundary after real completion publication, before reading the global quest filter.
 _ReadWriteBarrier();
 SetGlobalState(e->game,q->filter,13);
 }
}
