// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
};

struct D2QuestControlStrc
{
    char unk0x00[0x2C];
    unsigned char nState;                   // 0x2C
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x20D1];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};
struct Ex
{
    char unk0x00;
    bool bTimerActive;                      // 0x01
    bool bFlag02;                           // 0x02
    bool bFlag03;                           // 0x03
    bool bFlag04;                           // 0x04
    bool bFlag05;                           // 0x05
    char unk0x06[0x6];
    bool bSeals[5];                         // 0x0C
    char unk0x11[0x3];
    bool bDiabloKilled;                     // 0x14
    bool bFlag15;                           // 0x15
    unsigned long long nKillTime;           // 0x18
    int unk0x20;                            // 0x20
    char unk0x24[0x24];
    D2ActiveRoomStrc* pRoom;                // 0x48
    char unk0x50[0x8];
    int nBossesKilled;                      // 0x58
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    unsigned char nActNo;                   // 0x010
    bool bNotIntro;                         // 0x011
    char unk0x12[0xE];
    Ex tQuestDataEx;          // 0x020
};
union _LARGE_INTEGER
{
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, void (*pfCallback)());   // 0x0000000140378CE0
// iblis: differs the same object under the type this unit uses
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, void (*pfCallback)(), int nTicks);   // 0x00000001403669E0
// iblis: differs the same object under the type this unit uses
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same object under the type this unit uses
void IteratePlayers(D2QuestDataStrc* pQuestData, int nState, int nUnused, void (*pfCallback)(), bool bFlag);   // 0x0000000140367870
// iblis: differs the same object under the type this unit uses
void KillMonsters(D2GameStrc* pGame, Ex* pQuestDataEx);   // 0x0000000140433E40
void sub_000000014036B560();   // 0x000000014036B560
// iblis: differs the same object under the type this unit uses
void sub_0000000140433090();   // 0x0000000140433090
// iblis: differs the same object under the type this unit uses
void sub_00000001404330F0();   // 0x00000001404330F0
void SpawnDiablo();   // 0x0000000140433400
// iblis: differs the same object under the type this unit uses
void sub_00000001404339A0();   // 0x00000001404339A0
// iblis: differs the same object under the type this unit uses
void sub_0000000140433910();   // 0x0000000140433910
// iblis: differs the same object under the type this unit uses
void sub_0000000140433D30();   // 0x0000000140433D30
// iblis: differs the same object under the type this unit uses

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// A monster of the Chaos Sanctuary has died: Diablo's death ends the quest, the third seal boss's brings him out.
// 0x0000000140433F70
void ACT4Q2_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    Ex* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestArg->pTarget && pQuestArg->pTarget->dwClassId == 243)
    {
        D2GameStrc* pGame = pQuestData->pGame;
        if (pGame->nItemsTxtVersion == 1)
        {
            pGame->pQuestControl->nState = 13;
            SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_000000014036B560);
        }
        pQuestDataEx->bDiabloKilled = true;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pTarget);
        if (!pRoom)
            return;
        pQuestDataEx->pRoom = pRoom;
        if (pQuestArg->pPlayer)
        {
            if (!pQuestData->tQuestDataEx.bTimerActive)
            {
                pQuestDataEx->bFlag02 = false;
                pQuestDataEx->bFlag03 = true;
                pQuestDataEx->bFlag04 = true;
                pQuestDataEx->bFlag05 = true;
                pQuestDataEx->bFlag15 = false;
                pQuestDataEx->bTimerActive = true;
                pQuestDataEx->nKillTime = TIME_GetNanoseconds();
                QUESTS_CreateTimer(pQuestData, SpawnDiablo, 1);
            }
            if (!pQuestData->bNotIntro)
                return;
            D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
            D2_ASSERT(pQuestFlags);
        }
        if (!pQuestData->bNotIntro)
            return;
        pQuestDataEx->unk0x20 = 0;
        IteratePlayers(pQuestData, 13, 0, sub_00000001404339A0, true);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_0000000140433D30);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_0000000140433910);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_0000000140433090);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001404330F0);
    }
    else
    {
        ++pQuestDataEx->nBossesKilled;
        if (pQuestDataEx->nBossesKilled == 3)
        {
            for (int i = 0; i < 5; ++i)
            {
                if (!pQuestDataEx->bSeals[i])
                    return;
            }
            KillMonsters(pQuestData->pGame, pQuestDataEx);
            if (!pQuestDataEx->bTimerActive)
            {
                pQuestDataEx->nKillTime = 0;
                pQuestDataEx->bFlag02 = true;
                pQuestDataEx->bFlag03 = false;
                pQuestDataEx->bTimerActive = true;
                QUESTS_CreateTimer(pQuestData, SpawnDiablo, 1);
            }
        }
    }
}
