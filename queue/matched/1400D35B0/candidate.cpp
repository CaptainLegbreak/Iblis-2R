// The controller's search for a target: called for each unit near the player with its distance and kind, it keeps the
// best one so far. A skill 357 being aimed only takes units it can be used on, and weighs the unit against the best
// so far; an item has to be within reach, another player has to stand in town too or be attackable.
struct D2TxtRecord_0000000140254330_1400D35B0
{
    char _unk0x000[0x127];
    unsigned char nFlags127;                // 0x127
};

struct D2DrlgLevelStrc
{
    char _unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc_1400D35B0
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};

struct D2UnitStrc_1400D35B0
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwAnimMode;                         // 0x00C
    char _unk0x010[0x1BD - 0x010];
    unsigned char nDataSet;                 // 0x1BD
};

struct Registry_1400BD800
{
    char _unk0x0000[0x1334];
    bool bFlag1334;                         // 0x1334
};

struct Owner_1400D5AD0
{
    char pad000[0xCF0];
    int nRange;                             // 0xCF0
};

// what the search holds by reference
struct Search_1400D35B0
{
    float* pBestDistance;                   // 0x00
    int* pSkill;                            // 0x08
    D2UnitStrc_1400D35B0** ppPlayer;                  // 0x10
    D2UnitStrc_1400D35B0** ppBest;                    // 0x18
    Owner_1400D5AD0* pOwner;                // 0x20
    D2UnitStrc_1400D35B0** ppTarget;                  // 0x28
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DDF000[32];   // 0x0000000141DDF000
extern bool g_0000000141DE56A4;   // 0x0000000141DE56A4
int sub_000000014006D0B0(D2UnitStrc_1400D35B0* pUnit, D2UnitStrc_1400D35B0* pTarget, int nSkillId);   // 0x000000014006D0B0
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_000000014006D390(D2UnitStrc_1400D35B0* pUnit, D2UnitStrc_1400D35B0* pTarget, int nSkillId);   // 0x000000014006D390
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_000000014006D6C0(D2UnitStrc_1400D35B0* pUnit, D2UnitStrc_1400D35B0* pTarget, int nSkillId);   // 0x000000014006D6C0
D2UnitStrc_1400D35B0* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
// iblis: differs the parameters the caller really passes, and types of this unit
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
bool sub_00000001400D5AD0(Owner_1400D5AD0* pOwner, D2UnitStrc_1400D35B0* pUnit, D2UnitStrc_1400D35B0* pTarget);   // 0x00000001400D5AD0
// iblis: differs the parameters the caller really passes, and types of this unit
D2ActiveRoomStrc_1400D35B0* UNITS_GetRoom(D2UnitStrc_1400D35B0* pUnit);   // 0x0000000140237CA0
// iblis: differs the parameters the caller really passes, and types of this unit
int UNITS_IsInMeleeRange(D2UnitStrc_1400D35B0* pUnit, D2UnitStrc_1400D35B0* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
// iblis: differs the parameters the caller really passes, and types of this unit
D2TxtRecord_0000000140254330_1400D35B0* sub_0000000140254330(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_00000001402817F0(D2UnitStrc_1400D35B0* first, D2UnitStrc_1400D35B0* second);   // 0x00000001402817F0
// iblis: differs the parameters the caller really passes, and types of this unit

inline int UNITS_GetType(D2UnitStrc_1400D35B0* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc_1400D35B0* pRoom)
{
    if (!pRoom)
        return 0;
    switch (pRoom->pDrlgRoom->pLevel->nLevelId)
    {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        default:
            return 0;
    }
}

inline bool IsInTown(D2UnitStrc_1400D35B0* pUnit)
{
    if (!pUnit)
        return true;
    D2ActiveRoomStrc_1400D35B0* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return true;
    if (DUNGEON_IsRoomInTown(pRoom))
        return true;
    return false;
}

inline bool IsPanelOpen(int nPanel)
{
    return g_0000000141DDF000[nPanel];
}

inline bool IsShown()
{
    if (g_0000000141DCF25F)
        return sub_00000001400BD800()->bFlag1334;
    return IsPanelOpen(12);
}

inline bool IsBetter(D2UnitStrc_1400D35B0* pUnit, float fDistance, D2UnitStrc_1400D35B0* pBest, float fBestDistance)
{
    bool bBetter = fDistance > fBestDistance;
    if (UNITS_GetType(pUnit) == 4 && UNITS_GetType(pBest) == 2)
    {
        D2TxtRecord_0000000140254330_1400D35B0* pRecord = sub_0000000140254330(pUnit->nDataSet, pBest->dwClassId);
        if (pRecord && (pRecord->nFlags127 & 4))
            bBetter = false;
    }
    if (UNITS_GetType(pUnit) != UNITS_GetType(pBest) && (!UNITS_GetType(pUnit) || !UNITS_GetType(pBest)))
        bBetter = UNITS_GetType(pUnit) != 0;
    if (!UNITS_GetType(pUnit) && pUnit->dwAnimMode == 17)
        bBetter = true;
    return bBetter;
}

inline bool IsInReach(D2UnitStrc_1400D35B0* pUnit, D2UnitStrc_1400D35B0* pTarget, int nMargin)
{
    const int nDistance = sub_00000001402817F0(pUnit, pTarget);
    int nRange = 0;
    UNITS_IsInMeleeRange(pUnit, pTarget, 0, &nRange);
    return nDistance < nRange + nMargin;
}

// 0x00000001400D35B0
void sub_00000001400D35B0(Search_1400D35B0* pSearch, D2UnitStrc_1400D35B0* pUnit, float fDistance, int nKind)
{
    bool bBetter = fDistance > *pSearch->pBestDistance;
    if (*pSearch->pSkill == 357)
    {
        if (nKind == 8 && !sub_000000014006D0B0(*pSearch->ppPlayer, pUnit, 357) && !sub_000000014006D390(*pSearch->ppPlayer, pUnit, 357) && !sub_000000014006D6C0(*pSearch->ppPlayer, pUnit, 357))
            bBetter = false;
        else if (*pSearch->ppBest)
            bBetter = IsBetter(pUnit, fDistance, *pSearch->ppBest, *pSearch->pBestDistance);
    }
    if (bBetter && (*pSearch->ppTarget)->dwUnitType == 4)
    {
        if (!UNITS_GetType(pUnit))
        {
            Owner_1400D5AD0* pOwner;
            D2UnitStrc_1400D35B0* pPlayer;
            bBetter = (nKind == 9 || (IsInTown(pUnit) && IsInTown(sub_000000014006B290(g_PlayerIndex)))) && (pOwner = pSearch->pOwner, pPlayer = sub_000000014006B290(g_PlayerIndex), sub_00000001400D5AD0(pOwner, pPlayer, pUnit));
        }
        else
        {
            const bool bShown = IsShown();
            if (UNITS_GetType(pUnit) == 4 && g_0000000141DE56A4 && !bShown)
                bBetter = false;
            else
            {
                const int nRange = pSearch->pOwner->nRange;
                bBetter = IsInReach(sub_000000014006B290(g_PlayerIndex), pUnit, nRange);
            }
        }
    }
    if (bBetter)
    {
        *pSearch->ppBest = pUnit;
        *pSearch->pBestDistance = fDistance;
    }
}
