// 0x000000014042E350  Source/D2Game/Player/PlrModes.cpp
// Adapted from Iblis-Codex EVENTS_ManaRegen (1.14d, Source/D2Game/PLAYER/PlrModes.cpp) and D2MOO (MIT): one mana
// regeneration tick. D2R passes the game for the data set and reports whether mana was added. The ratio helper is
// 1.14d's DATATBLS_ApplyRatio.
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2Record0FCFC0
{
    char _unk0x00[0x36];
    unsigned char nManaRegen;                        // +0x36
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2Record0FCFC0* DATATBLS_GetCharStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400FCFC0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F4180
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x000000014042E350
bool EVENTS_ManaRegen(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);
        const int nMaxMana = sub_00000001402F4E20(pUnit);
        int nManaRecovery = 0;
        if (!STATES_CheckState(pUnit, 85))
        {
#line 1931 "D2Game\\src\\Player\\PlrModes.cpp"
            const D2Record0FCFC0* pCharStatsTxtRecord = DATATBLS_GetCharStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
            if (!pCharStatsTxtRecord)
            {
                return false;
            }

            int nManaRegen = 25 * pCharStatsTxtRecord->nManaRegen;
            if (!nManaRegen)
            {
                nManaRegen = 7500;
            }

            nManaRecovery = nMaxMana / nManaRegen;
            nManaRecovery = nManaRecovery < 1 ? 1 : nManaRecovery;

            nManaRecovery = DATATBLS_ApplyRatio(nManaRecovery, STATLIST_UnitGetStatValue(pUnit, 27, 0) + 100, 100);
        }

        nManaRecovery += STATLIST_UnitGetStatValue(pUnit, 26, 0);
        if (nMaxMana <= nMana && nManaRecovery > 0)
        {
            D2StatListStrc* pManaPotStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 106);
            if (pManaPotStatList)
            {
                sub_00000001402F7920_Forward(pUnit, pManaPotStatList);
                sub_00000001402F4180(pGame->nDataSet, pManaPotStatList);
            }
        }

        if (nManaRecovery > nMaxMana - nMana)
        {
            nManaRecovery = nMaxMana - nMana;
        }

        if (nManaRecovery < -nMana)
        {
            nManaRecovery = -nMana;
        }

        if (nManaRecovery)
        {
            sub_00000001402F34F0(pUnit, 8, nManaRecovery, 0);
            return true;
        }
    }

    return false;
}
