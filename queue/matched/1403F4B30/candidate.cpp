// argument 6 of Drop (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2BitBufferStrc{unsigned char* pBuffer;};struct Control {char pad[12];int active;D2BitBufferStrc* flags;char pad18[20];unsigned char fx;};
struct D2GameStrc {char p0[0x104];unsigned char slot,p105,version;char p107[0x69];int frame;char p174[0x2064];Control* control;char p21e0[0x50];D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];};
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int,D2GameStrc*,unsigned);
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

struct D2UnitStrc{int type,cls,id;char pC[0x10c];unsigned drop;char p11c[0x3c];D2UnitStrc* hashNext;};
struct D2QuestDataStrc;struct Args {D2GameStrc* game;void* other;D2UnitStrc* target;D2UnitStrc* player;};
using Callback=void(*)(D2QuestDataStrc*,Args*);using Iterate=int(*)(D2GameStrc*,D2UnitStrc*,void*);using Timer=bool(*)(D2GameStrc*,D2QuestDataStrc*);
struct D2QuestDataStrc{int id,pad4;D2GameStrc* game;unsigned char act,notIntro;char p12[14];unsigned char timerStarted,portal;char p22[2];int portalGUID;char p28[4];int portalMode;char p30[4];int dropped;unsigned char stone;char p39[3];int toDrop;char p40[0x280];Callback callback10;};
struct Owner_1402C4E80;struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80*,Unit_1402C4E80*); // 0x00000001402C4E80
inline D2BitBufferStrc* Record(D2GameStrc*g,D2UnitStrc*u){return (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)g,(Unit_1402C4E80*)u);}
inline bool Flag(D2BitBufferStrc*p,int n){D2_ASSERT(p);return(p->pBuffer[44+n/8]&(1u<<(n&7)))!=0;}
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                              // 0x08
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
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.

void C10(); // 0x00000001403B0660
int C1(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403F4070
struct Unit_1403F49B0;
int C2(D2GameStrc*,Unit_1403F49B0*); // 0x00000001403F49B0
int C3(D2GameStrc*,D2UnitStrc*); // 0x00000001403F4A40
int C4(D2GameStrc*,D2UnitStrc*); // 0x00000001403F4AA0
bool T(D2GameStrc*,D2QuestDataStrc*); // 0x00000001403F4880
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
int FX(D2GameStrc*,D2UnitStrc*); // 0x0000000140320170
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,Iterate); // 0x000000014032D5F0
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void QUESTS_CreateTimer(D2QuestDataStrc*,Timer,int); // 0x000000014031B570
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void Grant(D2GameStrc*,D2UnitStrc*,D2BitBufferStrc*); // 0x00000001403F3FF0
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x0000000140238380
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
struct D2TxtRecord_0000000140254330 {char data[0x168];};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x00000001402EC000
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
struct D2ItemDropStrc;
D2UnitStrc* Drop(D2GameStrc*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x00000001402E3B40
// iblis: differs complete local93847 DropItemAtUnit source proves pointer result and seven arguments; retail tests RAX and stock normalizer independently removes unused arguments5/6. Earlier void/Unit third-argument declaration is weak.
// Callback pointer adapters explicitly retain canonical smaller signatures while adapting to the generic gameplay iterator ABI.
// Real empty source bodies: Codex QUESTS.CPP00545990 and a4q3.cpp OnSoulstonesDropped; no emitted calls.
inline void D2GameReturn(D2QuestDataStrc*,Args*,int){}
inline void OnSoulstonesDropped(D2GameStrc*,int){}
// 0x00000001403F4B30
void ACT3Q6_Callback08_MonsterKilled(D2QuestDataStrc*q,Args*a){QUESTS_StateDebug(q->game,"killed boss for quest");QUESTS_StateDebug_Inline(q, 6);q->callback10=reinterpret_cast<Callback>(C10);
 if(q->notIntro){if(a->player&&!Flag(Record(q->game,a->player),0)){D2GameReturn(q,a,62);if(!Flag(Record(q->game,a->player),11))++q->toDrop;Grant(a->game,a->player,Record(q->game,a->player));}
 SUNIT_IterateUnitsOfType(a->game,0,a->target,C1);SUNIT_IterateUnitsOfType(a->game,0,a->target,reinterpret_cast<Iterate>(C2));SUNIT_IterateUnitsOfType(a->game,0,a->target,reinterpret_cast<Iterate>(C3));SUNIT_IterateUnitsOfType(a->game,0,a->target,reinterpret_cast<Iterate>(C4));if(!q->timerStarted){QUESTS_CreateTimer(q,T,12);q->timerStarted=1;}}
 auto control=a->game->control;D2_ASSERT(control->active);D2_ASSERT(control->flags);control->flags->pBuffer[45]|=32;
 if(q->portal){unsigned guid=q->portalGUID;D2_ASSERT(q->game);auto bucket=sub_000000014032BC10(2,q->game,guid);D2UnitStrc* object=nullptr;if(bucket){object=*bucket;while(object&&(unsigned)object->id!=guid)object=object->hashNext;}if(object){UNITS_ChangeAnimMode(object,1);auto record=sub_0000000140254330(q->game->version,object->cls);unsigned frames=*(unsigned*)(record->data+0x9c);Event(q->game,object,1,q->game->frame+(frames>>8),nullptr,0,0,0);}}
 q->portalMode=2;D2_ASSERT(a->target);a->target->drop=' ssm';{int itemLevel;for(int i=0;i<q->toDrop;++i)if(Drop(a->game,a->target,2,&itemLevel,nullptr,0,0)){++q->dropped;q->stone=1;}}OnSoulstonesDropped(q->game,q->dropped);auto fxGame=q->game;fxGame->control->fx=11;SUNIT_IterateUnitsOfType(fxGame,0,nullptr,reinterpret_cast<Iterate>(FX));
}

