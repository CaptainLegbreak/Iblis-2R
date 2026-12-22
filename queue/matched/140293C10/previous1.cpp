#include "D2Assert.h"

typedef unsigned char uint8_t;
struct D2UnitStrc;

struct Record_140078600
{
    char aUnk00[0x38];
    short aSkills[3];   // 0x38
};
Record_140078600* sub_0000000140078600(uint8_t nType, int nId);   // 0x0000000140078600

struct D2SkillsTxt
{
    char aUnk000[0x10C];
    uint8_t nParam10C;   // 0x10C
};
D2SkillsTxt* sub_00000001400DD730(uint8_t nVersion, int nSkillId);   // 0x00000001400DD730
// iblis: differs the record is the skills table row, whose byte at 0x10C this function reads

struct D2DataTablesStrc
{
    char unk0x00[0x1160];
    int nSkillsTxtRecordCount;   // 0x1160
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;   // 0x00
    void* pUnused;                   // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
// iblis: differs only the skills record count at 0x1160 is declared here

int MISSILE_GetMinElemDamage(uint8_t nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nSkillId, int nLevel);   // 0x00000001402DB8F0
int sub_00000001402933C0(D2UnitStrc* pUnit, uint8_t nParam);   // 0x00000001402933C0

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
// 0x0000000140293C10
int sub_0000000140293C10(uint8_t nVersion, D2UnitStrc* pUnit, int nId, int nLevel, int nIndex)
{
    if (nLevel <= 0 || nIndex < 0 || nIndex > 2)
        return 0;

    Record_140078600* pRecord = sub_0000000140078600(nVersion, nId);
    if (!pRecord)
        return 0;

    int nSkillId = pRecord->aSkills[nIndex];
    if (nSkillId < 0)
        return 0;

    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nSkillId >= g_aDataTables[nVersion].pDataTables->nSkillsTxtRecordCount)
        return 0;

    D2SkillsTxt* pSkillsTxt = sub_00000001400DD730(nVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;

    int nValue = MISSILE_GetMinElemDamage(nVersion, nullptr, pUnit, nSkillId, nLevel);
    if (pUnit)
        nValue += DATATBLS_ApplyRatio(nValue, sub_00000001402933C0(pUnit, pSkillsTxt->nParam10C), 100);
    return nValue >> 8;
}
