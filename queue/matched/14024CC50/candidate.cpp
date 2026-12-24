#include "D2Assert.h"

typedef unsigned char uint8_t;
struct D2UnitStrc;

struct Record_14006E6C0
{
    char aUnk00[0x38];
    short aSkills[3];   // 0x38
};
Record_14006E6C0* sub_000000014006E6C0(uint8_t nType, int nId);   // 0x000000014006E6C0

struct D2SkillsTxt
{
    char aUnk000[0x10C];
    uint8_t nParam10C;   // 0x10C
};
D2SkillsTxt* sub_00000001400C5F30(uint8_t nVersion, int nSkillId);   // 0x00000001400C5F30
// iblis: differs the record is the skills table row, whose byte at 0x10C this function reads

struct D2DataTablesStrc
{
    char unk0x00[0x1128];
    int nSkillsTxtRecordCount;   // 0x1160
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;   // 0x00
    void* pUnused;                   // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

int MISSILE_GetMinElemDamage(uint8_t nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nSkillId, int nLevel);   // 0x0000000140293B60
int MasteryPercent(D2UnitStrc* pUnit, uint8_t nParam);   // 0x000000014024C400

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

// Minimum elemental damage of one of the record's three skills at a level, plus the owner's percentage bonus, in whole points (>> 8).
// 0x000000014024CC50
int sub_000000014024CC50(uint8_t nVersion, D2UnitStrc* pUnit, int nId, int nLevel, int nIndex)
{
    if (nLevel <= 0 || nIndex < 0 || nIndex > 2)
        return 0;

    Record_14006E6C0* pRecord = sub_000000014006E6C0(nVersion, nId);
    if (!pRecord)
        return 0;

    int nSkillId = pRecord->aSkills[nIndex];
    if (nSkillId < 0)
        return 0;

    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nSkillId >= g_aDataTables[nVersion].pDataTables->nSkillsTxtRecordCount)
        return 0;

    D2SkillsTxt* pSkillsTxt = sub_00000001400C5F30(nVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;

    int nValue = MISSILE_GetMinElemDamage(nVersion, nullptr, pUnit, nSkillId, nLevel);
    if (pUnit)
        nValue += DATATBLS_ApplyRatio(nValue, MasteryPercent(pUnit, pSkillsTxt->nParam10C), 100);
    return nValue >> 8;
}
