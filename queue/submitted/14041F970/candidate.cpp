#include "D2Assert.h"

struct D2GameStrc;

struct D2StatListStrc
{
    char p000[0x1C];
    int dwFlags;                            // 0x01C
    char p020[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x84];
    D2StatListStrc* stats;            // 0x088
    char p090[0x48];
    D2GameStrc* pUnkD8;                      // 0x0D8
    char p0E0[0xDD];
    unsigned char nVersion;                 // 0x1BD
};

struct D2DataTablesStrc
{
    char p000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int SKILLITEM_HandleItemEffectSkill(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2UnitStrc* pTarget, int nX, int nY, int* pTargetType, int* pTargetId, int* pNewX, int* pNewY, int nEffect);   // 0x000000014041F2E0
// iblis: differs the same object under the type this unit uses
void sub_000000014036ECC0(D2UnitStrc* pUnit, int nParam1, int nParam2, unsigned short nParam3, unsigned short nParam4, int nParam5);   // 0x000000014036ECC0
// iblis: differs the same object under the type this unit uses

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int STATLIST_CheckState(D2StatListStrc* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1 << (nState & 31));
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        if (nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
            return 0;
        return STATLIST_CheckState(pUnit->stats, nState);
    }
    return 0;
}

// Casts a skill at a place, unless the unit can't be interrupted, and tells the clients where it went.
// 0x000000014041F970
int sub_000000014041F970(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nX, int nY, int nEffect)
{
    if (!pUnit)
        return 0;
    D2GameStrc* pUnkD8 = pUnit->pUnkD8;
    if (!pUnkD8)
        return 0;
    if (STATES_CheckState(pUnit, 54))
        return 0;

    int nTargetType = 6;
    int nTargetId = -1;
    int nNewX = 0;
    int nNewY = 0;
    if (!SKILLITEM_HandleItemEffectSkill(pUnkD8, pUnit, nSkillId, nSkillLevel, nullptr, nX, nY, &nTargetType, &nTargetId, &nNewX, &nNewY, nEffect))
        return 0;

    int nFinalX = nNewX;
    int nFinalY;
    if (!nFinalX)
    {
        nFinalX = nX;
        nFinalY = nY;
    }
    else
    {
        nFinalY = nNewY;
    }
    sub_000000014036ECC0(pUnit, nSkillId, nSkillLevel, nFinalX, nFinalY, nEffect);
    return 1;
}
