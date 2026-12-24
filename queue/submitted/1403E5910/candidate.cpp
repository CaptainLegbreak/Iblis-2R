// Complete primary a4q1 ScrollMessage and fullsupported5E6D70. Ordinary questflags/reward/stat events only; opaque quest speech/log unchanged.
#include "D2Assert.h"
// 0x00000001405E6D70  Source/D2Game/Quests/a4q1.cpp
// Adapted from Iblis-Codex ACT4Q1_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a4q1.cpp) and D2MOO (MIT):
// The Fallen Angel messages: Tyrael 670 starts the quest and 676 rewards it, Izual's ghost 675 marks him heard.
struct D2UnitStrc;
struct D2BitBufferStrc{unsigned char*pBuffer;};struct QuestControl{char gap[0xC];int valid;D2BitBufferStrc*flags;};
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;char gap105[0x20D3];QuestControl*control; // +0x21D8
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];unsigned short count;
};

struct D2Act4Quest1Strc
{
    char _unk0x00[0xF];
    unsigned char bIzualGhostActivated;              // +0x0F
    char _unk0x10[0x1];
    unsigned char bTyraelActivated;                  // +0x11
    unsigned char bGhostActivated;                   // +0x12
    unsigned char bGhostSpeechDone;                  // +0x13
    char _unk0x14[0x5];
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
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
    D2Act4Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x39[0x1AF];
    D2QuestGUIDStrc players;               // +0x1E8
    char _unk0x26C[4];
    QUESTCALLBACK apfCallbacks[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuest;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfnCallback;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct StatList;struct D2UnitStrc{int type,classId,id,mode;char gap10[0x78];StatList*stats;char gap90[0x12D];unsigned char version;};
void* Flags(D2GameStrc*,D2UnitStrc*); // 0x00000001402C4E80
// iblis: differs actual game/player pointer view of canonical fulltwo PLAYER_GetQuestFlags ABI.
const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x0000000141578EC0
const int g_dwInvBitMasks[32]={0xfffffffeu,0xfffffffdu,0xfffffffbu,0xfffffff7u,0xffffffefu,0xffffffdfu,0xffffffbfu,0xffffff7fu,0xfffffeffu,0xfffffdffu,0xfffffbffu,0xfffff7ffu,0xffffefffu,0xffffdfffu,0xffffbfffu,0xffff7fffu,0xfffeffffu,0xfffdffffu,0xfffbffffu,0xfff7ffffu,0xffefffffu,0xffdfffffu,0xffbfffffu,0xff7fffffu,0xfeffffffu,0xfdffffffu,0xfbffffffu,0xf7ffffffu,0xefffffffu,0xdfffffffu,0xbfffffffu,0x7fffffffu}; // 0x0000000141578E10
__forceinline int BITMANIP_GetBitState(unsigned char* p, int n) { return p[n >> 3] & g_dwBitMasks[n & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p, int q, int n) { D2_ASSERT(p); unsigned nBase = 16 * q; return BITMANIP_GetBitState(p->pBuffer, (long long)nBase + n) != 0; }
__forceinline void BITMANIP_SetBitState(unsigned char* p, int n) { p[n >> 3] |= g_dwBitMasks[n & 7]; }
__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* p, int q, int n) { D2_ASSERT(p); unsigned nBase = 16 * q; BITMANIP_SetBitState(p->pBuffer, (long long)nBase + n); }
__forceinline void BITMANIP_MaskBitState(unsigned char* p, int n) { p[n >> 3] &= g_dwInvBitMasks[n & 7]; }
__forceinline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* p, int q, int n) { D2_ASSERT(p); unsigned nBase = 16 * q; BITMANIP_MaskBitState(p->pBuffer, (long long)nBase + n); }
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int) { int nId = -1; if (u) nId = u->id; return nId; }
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x000000014032D5F0
// iblis: differs true source-known ordinary game/unit callback prefix view, all4formals retained.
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
struct Owner_14031C510;
void QUESTS_UnitIterate(Owner_14031C510*, int, void*, int(*)(D2GameStrc*,D2UnitStrc*,void*), char); // 0x000000014031C510
inline void UnitIterateInline(D2QuestDataStrc*q,int state,D2UnitStrc*u,QUESTUNITITERATE callback,bool iterate){q->nState=(unsigned char)state;if(iterate){D2_ASSERT(callback);SUNIT_IterateUnitsOfType(q->pGame,0,u,callback);}}
// Complete true primaryQUESTS.CPP1032 actual body, inlined at native true site; false site retains opaque canonical call.
void sub_0000000140320230(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x0000000140320230
// Known opaque quest NPCspeechnotification unchanged; no transportimplementation here.
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc*p,int id){if(p->count>=32)return;for(int i=0;i<p->count;++i)if(p->nPlayerGUIDs[i]==id)return;p->nPlayerGUIDs[p->count++]=id;}
inline void QUESTS_SetGlobalState(D2GameStrc*g,int q,int state){D2_ASSERT(g->control->valid);auto flags=g->control->flags;D2_ASSERT(flags);QUESTRECORD_SetQuestState(flags,q,state);}
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc*,int); // 0x0000000140281390
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E2F0
// iblis: differs complete submitted254130 actualfiveformalAddStat ABI, typed listprefix.
struct Registry_140244490;
Registry_140244490* Events(); // 0x0000000140244490
struct StatEvent{D2UnitStrc*unit;int stat,amount;};
void Dispatch(char*,const StatEvent*); // 0x000000014006E4A0
// iblis: differs complete verified2544F0 proves exact16B in-process StatChangeEvent payload, not an external packet.
inline void AddStat(D2UnitStrc*u,int stat,int amount,int layer){if(!amount)return;D2_ASSERT(u);STATLIST_AddStat(u->version,u->stats,stat,amount,(unsigned short)layer);if(amount>0){StatEvent event={u,stat,amount};Dispatch(reinterpret_cast<char*>(Events())+0x5C8,&event);}}
// Complete verified2544F0 ordinary statwrapper inlined; fourth layer isactualsource default0 here. No networklogic.
struct Unit_140320700;
void QuestLog(Unit_140320700*, int); // 0x0000000140320700
// iblis: differs the call here sets the whole register, so its second parameter is wider than a byte
// Actual sourceknown opaque questlog notification, no client/send implementation.
struct Game;
struct Unit;
int UpdateFlags(Game*, Unit*); // 0x00000001403E57E0
int Status(D2GameStrc*, D2UnitStrc*); // 0x00000001403E5890
// Full supported quest source plus exact current callbackaddresses and roles; passed opaque, no callbackbodywork.
// 0x00000001403E5910
void ACT4Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    D2GameStrc* pGame = pQuestData->pGame;
    const unsigned short nNpcId = pQuestArg->nNPCNo;
    const unsigned short nMessageId = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pFlags = (D2BitBufferStrc*)Flags(pGame,pQuestArg->pPlayer);
    if (nNpcId == 367)
    {
        if (nMessageId == 670)
        {
            pQuestDataEx->bTyraelActivated = 1;
            QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 2);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(UpdateFlags));
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            return;
        }

        if (nMessageId == 676 && QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuest, 1))
        {
            if (QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuest, 13))
            {
                if (pQuestData->nInitNo != 5)
                {
                    QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 5);
                    pQuestData->pfnCallback(pQuestData);
                    pQuestData->nStatusFlags = 0;
                    QUESTS_UnitIterate(reinterpret_cast<Owner_14031C510*>(pQuestData), 13, nullptr, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(Status), false);
                }

                pQuestData->apfCallbacks[2] = nullptr;
                QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->nQuest, 13);
            }

            QUESTRECORD_SetQuestState(pFlags, pQuestData->nQuest, 0);
            QUESTRECORD_ClearQuestState(pFlags, pQuestData->nQuest, 1);
            QUESTRECORD_ResetIntermediateStateFlags(pFlags, pQuestData->nQuest);
            AddStat(pQuestArg->pPlayer, 5, 2, 0);
            QuestLog(reinterpret_cast<Unit_140320700*>(pQuestArg->pPlayer), 22);
            QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a4q1.cpp", 207));
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
    else if (nNpcId == 406 && nMessageId == 675)
    {
        if (!pQuestDataEx->bIzualGhostActivated)
        {
            pQuestDataEx->bGhostSpeechDone = 0;
        }

        pQuestDataEx->bGhostActivated = 1;
        pQuestDataEx->bIzualGhostActivated = 1;
        QUESTRECORD_SetQuestState(pFlags, pQuestData->nQuest, 5);
        if (pQuestData->nState != 4)
        {
            pQuestData->nStatusFlags = 0;
            UnitIterateInline(pQuestData, 4, nullptr, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(Status), true);
        }
    }
}
