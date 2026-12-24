// 0x00000001403CE930  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction12_InifussTree (1.14d, Source/D2Game/Quests/a1q4.cpp) and D2MOO
// (MIT): the Tree of Inifuss drops the bark scroll for a player who has neither scroll and starts the quest.
#include "D2Assert.h"

struct D2UnitStrc {unsigned type,index;int id;unsigned mode;char a[0xB2-0x10];unsigned short sound;char b[4];D2UnitStrc* soundTarget;char c[0x118-0xC0];unsigned drop;char d[8];unsigned flags;};
struct D2SeedStrc;
struct D2ActiveRoomStrc;
struct D2ItemDropStrc;
struct D2BitBufferStrc {unsigned char* pBuffer;};
struct QuestControl;
struct Act1QuestData;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nSlot;                       // +0x104
    char _unk0x105[0x1];
    char _unk0x107[0x69];
    char tail[0x21D8-0x174];QuestControl* control;
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pPlayer;                             // +0x18
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];
};

struct D2Act1Quest4Strc
{
    char _unk0x00[0x30];
    int nInifussTreeGUID;                            // +0x30
    char _unk0x34[0x4];
    int nBarkScrollGUID;                             // +0x38
    char _unk0x3C[0xB];
    unsigned char bInifussTreeInitialized;           // +0x47
    char _unk0x48[0x3];
    unsigned char bBarkScrollDropped;                // +0x4B
    char _unk0x4C[0xC];
    int nInifussTreeObjectMode;                      // +0x58
    char _unk0x5C[0x24];
    unsigned char bScrollAcquired;                   // +0x80
    char _unk0x81[0x3];
    int nScrollsInGame;                              // +0x84
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
};

struct D2QuestArgStrc;
typedef void(*QUESTSEQFILTER)(Act1QuestData* pQuestData);
typedef void(*QUESTCALLBACK)(Act1QuestData* pQuestData, D2QuestArgStrc* pQuestArg);

struct Act1QuestData
{
    int id;                                    // +0x00
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char nState;                        // +0x13
    unsigned char nInitNo;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0xA8[0x1C8];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x20];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
    Act1QuestData* next;
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct QuestControl {Act1QuestData* first;};
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc*,D2UnitStrc*); // 0x00000001402C4E80
// iblis: differs known equivalent owner/player prefix view, returned entry is quest bitbuffer.
void* GetPlayerData(D2UnitStrc*); // 0x0000000140236970
// iblis: differs D2UnitStrc is the same proven unit-prefix ABI; opaque inventory/player-data pointer is forwarded unchanged.
D2UnitStrc* ITEMS_FindQuestItemInInventory(void*,unsigned,unsigned char); // 0x00000001402E4180
// iblis: differs typed item-pointer result and unsigned four-character item code preserve the canonical void-pointer/int Win64 representation.
D2UnitStrc* sub_00000001402E3B40(D2GameStrc*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x00000001402E3B40
// iblis: differs this complete caller proves returned RAX item pointer is consumed and R8D is quality2; prior single declaration void-return/pointer-quality conflicts with those observed uses. Full seven arguments retained for standard LTCG handling.
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x0000000140238380
// iblis: differs D2UnitStrc is the equivalent concrete unit prefix; parameter representation unchanged.
void sub_0000000140262540(D2UnitStrc*); // 0x0000000140262540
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
__forceinline void QUESTS_StateDebug_Inline(Act1QuestData* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
// iblis: differs concrete Act1QuestData shares id/game/state prefix with canonical Quest; unchanged opaque two-argument reporter.
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,D2UnitStrc*,QUESTUNITITERATE); // 0x000000014032D5F0
// iblis: differs typed game/unit callback view of canonical void-pointer/erased-function callback ABI, used only by the proven quest iterator call.
void CallbackDropped(Act1QuestData*,D2QuestArgStrc*); // 0x00000001403CCD30
// iblis: differs concrete Act1 quest/event layout view of the canonical Quest/Event pointer ABI.
int CallbackStatus(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403CB810
// iblis: differs typed iterator callback includes the standard ignored context slot; canonical entry consumes only game/unit and same address is passed opaque, never called directly here.

// iblis: differs D2GameStrc is the equivalent known game prefix; opaque diagnostic declaration otherwise matches canonical QUESTS_StateDebug.
// Actual Iblis-Codex Quests.cpp1032 helper; constant nonnull callback/true arguments inline naturally.
inline void QUESTS_UnitIterate(Act1QuestData*q,int state,D2UnitStrc*u,QUESTUNITITERATE callback,bool iterate){q->nState=(unsigned char)state;if(iterate){D2_ASSERT(callback);SUNIT_IterateUnitsOfType(q->pGame,0,u,callback);}}
// Real source helper view from QuestData lookup, nullable animation/id accessors and sound publication.
inline Act1QuestData* QUESTS_GetQuestData(D2GameStrc*g,int id){if(!g->control)return nullptr;for(auto*q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
inline unsigned UNITS_GetUnitMode(const D2UnitStrc*u){return u?u->mode:0;}
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){if(!u)return -1;return u->id;}
inline void SUNIT_AttachSound(D2UnitStrc*u,unsigned short sound,D2UnitStrc*t){D2_ASSERT(u);u->sound=sound;u->soundTarget=t;sub_0000000140262540(u);u->flags|=0x400;}
inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc*g,D2UnitStrc*u,unsigned code){auto diff=g->nSlot;auto inv=GetPlayerData(u);return ITEMS_FindQuestItemInInventory(inv,code,diff);}
inline void UNITS_SetDropItemCode(D2UnitStrc*u,unsigned code){D2_ASSERT(u);u->drop=code;}
template<int Q,int N>inline bool GetQuestState(D2BitBufferStrc*b){D2_ASSERT(b);return (b->pBuffer[Q*2+N/8]&(1u<<(N&7)))!=0;}
inline void ACT1Q4_DebugStartedQuest(Act1QuestData*q){QUESTS_StateDebug(q->pGame,"Started quest");}

// 0x00000001403CE930
int OBJECTS_OperateFunction12_InifussTree(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    Act1QuestData* pQuestData = QUESTS_GetQuestData(pOp->pGame, 4);
    if (!pQuestData->bNotIntro || pQuestData->nInitNo >= 6)
    {
        return 0;
    }

    D2UnitStrc* pPlayer = pOp->hPlayer;
    D2GameStrc* pGame = pOp->pGame;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame,pPlayer);
    if (GetQuestState<4,0>(pQuestFlags) || GetQuestState<4,1>(pQuestFlags))
    {
        return 0;
    }

    if (ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' dkb') || ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' skb'))
    {
        SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        return 0;
    }

    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    UNITS_SetDropItemCode(pOp->hObject, ' skb');
    D2UnitStrc* pItem;
    {
        int nItemLevel;
        pItem = sub_00000001402E3B40(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 0);
    }

    if (!pItem)
    {
        return 0;
    }

    SUNIT_AttachSound(pOp->hPlayer, 52, nullptr);
    ACT1Q4_DebugStartedQuest(pQuestData);
    QUESTS_StateDebug_Inline(pQuestData,4);
    pQuestData->pfCallback[9] = CallbackDropped;
    pQuestData->nStatusFlags = 0;
    QUESTS_UnitIterate(pQuestData,2,pOp->hPlayer,CallbackStatus,true);
    pQuestDataEx->bBarkScrollDropped = 1;
    pQuestDataEx->nBarkScrollGUID = UNITS_GetUnitId(pItem, "D2Game\\src\\Quests\\a1q4.cpp", 1669);
    pQuestDataEx->nInifussTreeObjectMode = 1;
    pQuestDataEx->bScrollAcquired = 1;
    ++pQuestDataEx->nScrollsInGame;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    pQuestDataEx->bInifussTreeInitialized = 1;
    pQuestDataEx->nInifussTreeGUID = UNITS_GetUnitId(pOp->hObject, "D2Game\\src\\Quests\\a1q4.cpp", 1675);
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
