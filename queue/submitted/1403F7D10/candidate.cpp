// Starts the Inferno and Arctic Blast missiles of a skill: a player who isn't already in state 12 needs the skill's
// start mana, and the skill's missile has to be in the missile table.
#include "D2Assert.h"

struct StatList
{
    char p000[0x1C];
    int flags;                       // 0x01C
    char p020[0xAD0];
    unsigned int dwStateFlags;              // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x84];
    StatList* stats;                        // 0x088
    char p090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Record_1401B7560
{
    char p000[0x68];
    short wSrvMissile;                         // 0x068
    char p06A[0x1BA];
    short nMinMana;                       // 0x224
};
struct D2DataTablesStrc
{
    char p000[0x298];
    int nStates;                            // 0x298
    char p29C[0xE8C];
    int nMissiles;                          // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* p08;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatRecord;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_00000001403F79D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nMissile);   // 0x00000001403F79D0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (nState < DATATBLS_GetDataTables(pUnit->tableIndex)->nStates)
            {
                StatList* pStatList = pUnit->stats;
                if (pStatList && pStatList->flags < 0)
                    return (pStatList->dwStateFlags & 0x1000) != 0;
            }
            break;
        }
    }
    return false;

}

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, int nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStat << 16) + nLayer, pRecord);
}

// 0x00000001403F7D10
int SKILLS_SrvSt11_Inferno_ArcticBlast(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkill = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkill)
        return 0;
    if (!STATES_CheckState(pUnit, 12) && pUnit && pUnit->dwUnitType == 0 && STATLIST_GetUnitStat(pUnit, 8, 0) < pSkill->nMinMana << 8)
        return 0;
    const int nMissile = pSkill->wSrvMissile;
    if (nMissile < 0 || nMissile >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissiles)
        return 0;
    return sub_00000001403F79D0(pGame, pUnit, nSkillId, nSkillLevel, nMissile);
}
