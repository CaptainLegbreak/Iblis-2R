#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
    char p018[0xC];
    D2SeedStrc tSeed;                       // 0x024
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x38];
    int dwDropItemCode;                     // 0x118
    char p11C[0xA1];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2Act1Quest6Strc
{
    char p000[0x18C];
    int nAndarielGUID;                      // 0x18C
    char p190[0x2];
    unsigned short nTimerInvocations;       // 0x192
    bool bAndarielKilled;                   // 0x194
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x0000000140378CE0
D2UnitStrc* DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x000000014032CE10
extern const int g_000000014164E268[7];   // 0x000000014164E268
extern const int g_000000014164E1F8[7];   // 0x000000014164E1F8
void sub_000000014042AB10(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags);   // 0x000000014042AB10
int sub_000000014042AB80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014042AB80
int sub_000000014042AF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014042AF30
int sub_000000014042AED0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014042AED0
int sub_000000014042A940(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014042A940
void sub_000000014042A9E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014042A9E0
bool sub_000000014042B0C0(D2GameStrc* pGame, D2QuestDataStrc* pQuest);   // 0x000000014042B0C0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, bool (*pfnCallback)(D2GameStrc*, D2QuestDataStrc*), int nTicks);   // 0x00000001403669E0

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline D2Act1Quest6Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act1Quest6Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline void UNITS_SetDropItemCode(D2UnitStrc* pUnit, int dwCode)
{
    D2_ASSERT(pUnit);
    pUnit->dwDropItemCode = dwCode;
}

inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl);
    return &pGame->pQuestControl->tSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

// ACT1Q6_Callback08_MonsterKilled (1.14d, body from Iblis-Codex): Andariel is dead: drops the gems and moves the quest on.
// 0x000000014042B1D0
void sub_000000014042B1D0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act1Quest6Strc* pQuestDataEx = GetDataEx(pQuestData);
    pQuestData->pfCallback[2] = nullptr;
    if (pQuestData->bNotIntro)
    {
        if (pQuestArg->pPlayer
            && !QUESTRECORD_GetQuestState(sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer), 6, 0)
            && !QUESTRECORD_GetQuestState(sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer), 6, 1))
        {
            D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
            sub_000000014042AB10(pQuestData->pGame, pQuestArg->pPlayer, pQuestFlags);
            int nItemLevel;
            for (int i = 0; i < 2; ++i)
            {
                const int nIndex = SEED_RollRandomNumber(QUESTS_GetGlobalSeed(pQuestData->pGame)) % 7;
                UNITS_SetDropItemCode(pQuestArg->pTarget, g_000000014164E268[nIndex]);
                // the fifth and sixth arguments are never read and the link removed them, so their values here are not known
                DropItem(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, 0, 0);
            }
            const int nIndex2 = SEED_RollRandomNumber(QUESTS_GetGlobalSeed(pQuestData->pGame)) % 7;
            UNITS_SetDropItemCode(pQuestArg->pTarget, g_000000014164E1F8[nIndex2]);
            DropItem(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, 0, 0);
            UNITS_SetDropItemCode(pQuestArg->pTarget, 0);
        }
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<UnitCallback>(sub_000000014042AB80));
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<UnitCallback>(sub_000000014042AF30));
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<UnitCallback>(sub_000000014042AED0));
    }
    pQuestDataEx->nAndarielGUID = UNITS_GetUnitId(pQuestArg->pTarget);
    pQuestDataEx->nTimerInvocations = 1;
    if (pQuestData->bNotIntro)
    {
        QUESTS_CreateTimer(pQuestData, sub_000000014042B0C0, 1);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback>(sub_000000014042A940));
    }
    pQuestDataEx->bAndarielKilled = true;
    QUESTS_StateDebug(pQuestData, 4);
    pQuestData->pfCallback[10] = sub_000000014042A9E0;
    pQuestData->pfCallback[8] = nullptr;
}
