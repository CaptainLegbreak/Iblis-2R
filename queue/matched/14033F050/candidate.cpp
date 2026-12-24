#include "D2Assert.h"
// 0x000000014033F050  Source/D2Game/Quests/a5q3.cpp
// Adapted from Iblis-Codex ACT5Q3_Callback03_ChangedLevel (1.14d, Source/D2Game/Quests/a5q3.cpp) and D2MOO (MIT):
// Prison of Ice. Entering the Crystalline Passage starts the quest, the Frozen River / Glacial Trail advance it,
// leaving Harrogath re-checks the player's record, and Nihlathak's levels mark Drehya's part as over.
struct D2UnitStrc;
struct D2BitBufferStrc {unsigned char* pBuffer;};
struct Quest_14033F050;

struct D2GameStrc
{
    char _unk0x000[0x104];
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
    int nOldLevel;                                   // +0x28
    int _unk0x2C;
    int nNewLevel;                                   // +0x30
};

struct D2Act5Quest3Strc
{
    char _unk0x00[0x84];
    int nDrehyaState;                                // +0x84
    int bNihlathakLeftTown;                          // +0x88
};

struct Quest_14033F050
{
    int nQuestId;                                    // +0x00
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char nInitNo;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest3Strc tAct5Quest3;                    // +0x20
    char _unk0xAC[0x244];
    int nQuestFilter;                                // +0x2F0
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

// Ordinary source helpers from QuestRecord.cpp, Fog BitManip.cpp and Quests/QUESTS.CPP.
// Visible definition of the actual immutable ordinary bit-mask table, as in Fog BitManip.
// 0x0000000141578EC0
const unsigned gdwBitMasks[32]={1u<<0,1u<<1,1u<<2,1u<<3,1u<<4,1u<<5,1u<<6,1u<<7,1u<<8,1u<<9,1u<<10,1u<<11,1u<<12,1u<<13,1u<<14,1u<<15,1u<<16,1u<<17,1u<<18,1u<<19,1u<<20,1u<<21,1u<<22,1u<<23,1u<<24,1u<<25,1u<<26,1u<<27,1u<<28,1u<<29,1u<<30,1u<<31};
__forceinline int BITMANIP_GetBitState(unsigned char*p,long long bit){return p[bit>>3]&gdwBitMasks[(int)bit&7];}
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc*b,int q,int state){D2_ASSERT(b);int base=16*q;return BITMANIP_GetBitState(b->pBuffer,(long long)base+state)!=0;}
struct Owner_1402C4E80;struct Unit_1402C4E80;
void* PlayerFlags(Owner_1402C4E80*,Unit_1402C4E80*); // 0x00000001402C4E80
struct Quest;struct Event;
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
__forceinline void QUESTS_StateDebug_Inline(Quest* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void QUESTS_QuickRemovePlayerGUID(Quest*,Event*); // 0x000000014031FB10
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x000000014032D5F0
void ACT5Q3_RemoveTownNpcs(Quest_14033F050*); // 0x000000014033E150
int Status(D2GameStrc*,D2UnitStrc*); // 0x000000014033D940
int UpdateState(D2GameStrc*,D2UnitStrc*); // 0x000000014033D9C0
int Finish(D2GameStrc*,D2UnitStrc*); // 0x000000014033EB90
__forceinline void QUESTS_UnitIterate(Quest_14033F050*q,int state,D2UnitStrc*u,QUESTUNITITERATE callback,bool iterate){q->fLastState=(unsigned char)state;if(iterate){D2_ASSERT(callback);SUNIT_IterateUnitsOfType(q->pGame,0,u,callback);}}

// 0x000000014033F050
void ACT5Q3_Callback03_ChangedLevel(Quest_14033F050* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nNewLevel = pQuestArg->nNewLevel;
    const int nOldLevel = pQuestArg->nOldLevel;
    if (pQuestArg->nNewLevel == 112)
    {
        if (pQuestData->bNotIntro && !pQuestData->nInitNo)
        {
            pQuestData->nInitNo = 1;
            ACT5Q3_RemoveTownNpcs(pQuestData);
        }
    }
    else if ((pQuestArg->nNewLevel == 113 || pQuestArg->nNewLevel == 114) && pQuestData->bNotIntro)
    {
        bool bStateChanged = false;
        if (pQuestData->nInitNo <= 2)
        {
            QUESTS_StateDebug_Inline(reinterpret_cast<Quest*>(pQuestData),3);
            bStateChanged = true;
        }

        if (!pQuestData->fLastState)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 1, nullptr,(QUESTUNITITERATE)Status, true);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr,(QUESTUNITITERATE)UpdateState);
        }
        else if (bStateChanged)
        {
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr,(QUESTUNITITERATE)UpdateState);
        }

        ACT5Q3_RemoveTownNpcs(pQuestData);
    }

    if (nOldLevel == 109)
    {
        QUESTS_QuickRemovePlayerGUID(reinterpret_cast<Quest*>(pQuestData),reinterpret_cast<Event*>(pQuestArg));
        if (pQuestData->nInitNo == 2)
        {
            D2GameStrc* pGame = pQuestArg->pGame;
            D2BitBufferStrc* pQuestFlags = static_cast<D2BitBufferStrc*>(PlayerFlags(reinterpret_cast<Owner_1402C4E80*>(pGame),reinterpret_cast<Unit_1402C4E80*>(pQuestArg->pPlayer)));
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) == 1)
            {
                return;
            }

            QUESTS_StateDebug_Inline(reinterpret_cast<Quest*>(pQuestData),3);
            if (!pQuestData->fLastState)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 1, nullptr,(QUESTUNITITERATE)Status, true);
            }

            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr,(QUESTUNITITERATE)UpdateState);
        }
    }

    if (nNewLevel < 121 || nNewLevel > 124 || !pQuestData->bNotIntro || pQuestData->nInitNo >= 5)
    {
        return;
    }

    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget,(QUESTUNITITERATE)Finish);
    pQuestData->nInitNo = 6;
    D2Act5Quest3Strc* pQuestDataEx = &pQuestData->tAct5Quest3;
    pQuestDataEx->nDrehyaState = 2;
    if (!pQuestDataEx->bNihlathakLeftTown)
    {
        pQuestDataEx->bNihlathakLeftTown = 1;
    }
}
