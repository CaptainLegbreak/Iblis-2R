// argument 6 of Drop (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2BitBufferStrc{unsigned char* pBuffer;};struct Control {char pad[12];int active;D2BitBufferStrc* flags;char pad18[20];unsigned char fx;};
struct D2GameStrc {char p0[0x104];unsigned char slot,p105,version;char p107[0x69];int frame;char p174[0x2064];Control* control;char p21e0[0x50];D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];};
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned);
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
struct Owner_14030DF30;struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30*,Unit_14030DF30*); // 0x000000014030DF30
inline D2BitBufferStrc* Record(D2GameStrc*g,D2UnitStrc*u){return (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)g,(Unit_14030DF30*)u);}
inline bool Flag(D2BitBufferStrc*p,int n){D2_ASSERT(p);return(p->pBuffer[44+n/8]&(1u<<(n&7)))!=0;}
extern int questDebug; // 0x0000000141D70684
void LogQuest(D2GameStrc*,const char*,int,int); // 0x000000014033F500
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void C10(); // 0x0000000140408F50
int C1(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014043F7E0
struct Unit_140440070;
int C2(D2GameStrc*,Unit_140440070*); // 0x0000000140440070
int C3(D2GameStrc*,D2UnitStrc*); // 0x0000000140440100
int C4(D2GameStrc*,D2UnitStrc*); // 0x0000000140440160
bool T(D2GameStrc*,D2QuestDataStrc*); // 0x000000014043FF40
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
int FX(D2GameStrc*,D2UnitStrc*); // 0x000000014036B560
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,Iterate); // 0x0000000140378CE0
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void QUESTS_CreateTimer(D2QuestDataStrc*,Timer,int); // 0x00000001403669E0
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void Grant(D2GameStrc*,D2UnitStrc*,D2BitBufferStrc*); // 0x000000014043F760
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
struct D2TxtRecord_000000014029C050 {char data[0x168];};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs typed gameplay prefix views have the same physical pointer/reference ABI as the verified generic Game/Unit/D2QuestDataStrc aliases; callback typing retains real gameplay argument roles.
struct D2ItemDropStrc;
D2UnitStrc* Drop(D2GameStrc*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x000000014032CE10
// iblis: differs complete local93847 DropItemAtUnit source proves pointer result and seven arguments; retail tests RAX and stock normalizer independently removes unused arguments5/6. Earlier void/Unit third-argument declaration is weak.
// Callback pointer adapters explicitly retain canonical smaller signatures while adapting to the generic gameplay iterator ABI.
// Real empty source bodies: Codex QUESTS.CPP00545990 and a4q3.cpp OnSoulstonesDropped; no emitted calls.
inline void D2GameReturn(D2QuestDataStrc*,Args*,int){}
inline void OnSoulstonesDropped(D2GameStrc*,int){}
// 0x00000001404401F0
void ACT3Q6_Callback08_MonsterKilled(D2QuestDataStrc*q,Args*a){if(questDebug)LogQuest(q->game,"killed boss for quest",21,4);QUESTS_StateDebug(q, 6);q->callback10=reinterpret_cast<Callback>(C10);
 if(q->notIntro){if(a->player&&!Flag(Record(q->game,a->player),0)){D2GameReturn(q,a,62);if(!Flag(Record(q->game,a->player),11))++q->toDrop;Grant(a->game,a->player,Record(q->game,a->player));}
 SUNIT_IterateUnitsOfType(a->game,0,a->target,C1);SUNIT_IterateUnitsOfType(a->game,0,a->target,reinterpret_cast<Iterate>(C2));SUNIT_IterateUnitsOfType(a->game,0,a->target,reinterpret_cast<Iterate>(C3));SUNIT_IterateUnitsOfType(a->game,0,a->target,reinterpret_cast<Iterate>(C4));if(!q->timerStarted){QUESTS_CreateTimer(q,T,12);q->timerStarted=1;}}
 auto control=a->game->control;D2_ASSERT(control->active);D2_ASSERT(control->flags);control->flags->pBuffer[45]|=32;
 if(q->portal){unsigned guid=q->portalGUID;D2_ASSERT(q->game);auto bucket=sub_0000000140377260(2,q->game,guid);D2UnitStrc* object=nullptr;if(bucket){object=*bucket;while(object&&(unsigned)object->id!=guid)object=object->hashNext;}if(object){UNITS_ChangeAnimMode(object,1);auto record=sub_000000014029C050(q->game->version,object->cls);unsigned frames=*(unsigned*)(record->data+0x9c);Event(q->game,object,1,q->game->frame+(frames>>8),nullptr,0,0,0);}}
 q->portalMode=2;D2_ASSERT(a->target);a->target->drop=' ssm';{int itemLevel;for(int i=0;i<q->toDrop;++i)if(Drop(a->game,a->target,2,&itemLevel,nullptr,0,0)){++q->dropped;q->stone=1;}}OnSoulstonesDropped(q->game,q->dropped);auto fxGame=q->game;fxGame->control->fx=11;SUNIT_IterateUnitsOfType(fxGame,0,nullptr,reinterpret_cast<Iterate>(FX));
}

