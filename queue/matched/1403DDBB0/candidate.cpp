#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* pNext;                // 0x38
};

struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    void* pMonsterData;                     // 0x010
    char unk0x018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x030[0x118];
    UnitEvent* events;               // 0x148
};

struct Game
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};

struct Record_1400670E0
{
    char unk0x000[0x90];
    short nAiDelay[3];                      // 0x090
    char unk0x096[0x24];
    short nAiParam[3];                      // 0x0BA
};

int STATLIST_GetUnitAlignment(Unit* pUnit);   // 0x000000014020F240
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_00000001402EB5B0(Game* pGame, UnitEvent* pTimer);   // 0x00000001402EB5B0
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int nEventType, unsigned int nFrame, int nCustomId, int nCustomParam, int nFlags);   // 0x00000001402EC310

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(Game* pGame, Unit* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

inline D2SeedStrc* UNITS_GetSeed(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline int UNITS_GetClassId(Unit* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwClassId;
}

__forceinline void D2GAME_EVENTS_Delete(Game* pGame, Unit* pUnit, int nEventType)
{
    D2_ASSERT(pUnit);
    for (UnitEvent* pTimer = pUnit->events; pTimer;)
    {
        UnitEvent* pNext = pTimer->pNext;
        if (pTimer->type == nEventType)
            sub_00000001402EB5B0(pGame, pTimer);
        pTimer = pNext;
    }
}

// Rolls whether an idle monster's event 7 is due and sets it after the delay its record gives for the difficulty.
// 0x00000001403DDBB0
void sub_00000001403DDBB0(Game* pGame, Unit* pUnit, int nParam)
{
    if (pUnit && pUnit->mode)
        return;
    if (STATLIST_GetUnitAlignment(pUnit))
        return;
    const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
    Record_1400670E0* pMonStatsTxt = sub_00000001400670E0(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    D2GAME_EVENTS_Delete(pGame, pUnit, 7);
    if (static_cast<int>(SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), 100)) < pMonStatsTxt->nAiParam[nDifficulty])
        EVENT_SetEvent(pGame, pUnit, 7, pGame->dwGameFrame + 1 + 10 * pMonStatsTxt->nAiDelay[nDifficulty], nParam, 0, 0);
}
