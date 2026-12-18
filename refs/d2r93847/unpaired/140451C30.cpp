// 0x0000000140451C30  Source/D2Game/Unit/SUnitDmg.cpp
// Adapted from Iblis-Codex SUNITDMG_ApplyStun (1.14d, Source/D2Game/UNIT/SUnitDmg.cpp) and D2MOO (MIT): stuns the
// defender for nStunLength frames (at most 250). Monsters of type flag 8 resist nine times in ten, bosses and
// monsters that cannot move are immune; in D2R a hireling's stun is capped by the difficulty record.
struct D2UnitStrc;
struct D2StatListStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2MonStatsTxt
{
    char _unk0x00[0x68];
    short nVelocity;                                 // +0x68
};

struct D2DifficultyLevelsTxt
{
    char _unk0x00[0x4C];
    int dwHirelingStunLength;                        // +0x4C
};

using StatListRemoveCallback = void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int MONSTERS_GetBossFlag(const D2MonStatsTxt* pRecord, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
const D2DifficultyLevelsTxt* sub_0000000140300830(unsigned char nDataSet, unsigned char nDifficulty);   // 0x0000000140300830
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void STATLIST_SetState(D2StatListStrc* list, int state);   // 0x00000001402F72F0
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove);   // 0x00000001402F7A50
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0
void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x0000000140451C30
void SUNITDMG_ApplyStun(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStunLength)
{
    if (nStunLength <= 0)
    {
        return;
    }

    if (UNITS_GetUnitType(pDefender) == 1)
    {
        if (sub_000000014038E870_CheckTypeFlag(pDefender, 8) && static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pAttacker)) % 100) < 90)
        {
            return;
        }

        if (MONSTERS_GetBossFlag(nullptr, pDefender))
        {
            return;
        }

#line 266 "D2Game\\src\\Unit\\SUnitDmg.cpp"
        const int nClassId = static_cast<short>(UNITS_GetUnitClassId(pDefender, __FILE__, __LINE__));
        const unsigned char nDataSet = UNITS_GetDataSet(pAttacker);
        if (!DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId)->nVelocity)
        {
            return;
        }

        if (MONSTERS_GetHirelingAct(pDefender))
        {
            D2GameStrc* pDefenderGame = SUNIT_GetGameFromUnit(pDefender);
            const int nMaxLength = sub_0000000140300830(pDefenderGame->nDataSet, pDefenderGame->nDifficulty)->dwHirelingStunLength;
            nStunLength = nStunLength < nMaxLength ? nStunLength : nMaxLength;
            if (nStunLength <= 0)
            {
                return;
            }
        }
    }

    if (nStunLength > 250)
    {
        nStunLength = 250;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pDefender, 21);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pAttacker);
    const int nStunEndFrame = pGame->dwGameFrame + nStunLength;
    if (!pStatList)
    {
#line 293 "D2Game\\src\\Unit\\SUnitDmg.cpp"
        const int nAttackerGUID = UNITS_GetUnitId(pAttacker, __FILE__, __LINE__);
        const int nAttackerType = UNITS_GetUnitType(pAttacker);
        D2StatListStrc* pNewStatList = STATLIST_AllocStatList(2, nStunEndFrame, nAttackerType, nAttackerGUID);
        EVENT_SetEvent(pGame, pDefender, 12, nStunEndFrame, 0, 0, 0);
        STATLIST_SetState(pNewStatList, 21);
        STATLIST_SetStatRemoveCallback(pNewStatList, sub_0000000140436240);
        STATLIST_MergeStatLists(pDefender, pNewStatList, 1);
        STATES_ToggleState(pDefender, 21, 1);
    }
    else
    {
        STATLIST_SetExpireFrame(pStatList, nStunEndFrame);
        EVENT_SetEvent(pGame, pDefender, 12, nStunEndFrame, 0, 0, 0);
    }
}
