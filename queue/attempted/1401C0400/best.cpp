#include "D2Assert.h"

struct D2UnitStrc
{
    char unk0x000[0x124];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[4];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560
{
    char unk0x000[0x16C];
    int nVelocityCalc;                      // 0x16C
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc* pUnit, int nSkill);   // 0x0000000140200DF0
int sub_00000001402E4EE0(unsigned char nVersion, int nMissile, int nLevel);   // 0x00000001402E4EE0
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
void sub_00000001401BB980(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissile, int nUnused, int nSkill, int nLevel, int nOwner, int nVelocity);   // 0x00000001401BB980

struct Tables
{
    char unk0x0000[0x1160];
    int missileCount;                       // 0x1160
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

__forceinline Tables* DATATBLS_Get(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// non-original: the test's result goes through a local; the original probably has an inline check here
__forceinline int IsZero(const void* p)
{
    int nResult = !p;
    int& rResult = nResult;
    return rResult;
}

// Fires the skill's missile from the unit, with the missile's velocity for the level plus the skill's own bonus.
// 0x00000001401C0400
int sub_00000001401C0400(D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    unsigned char nVersion = UNITS_GetVersion(pUnit);
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkill);
    if (IsZero(pRecord))
        return 0;
    const int nMissile = sub_0000000140200DF0(pUnit, nSkill);
    if (nMissile < 0 || nMissile >= DATATBLS_Get(nVersion)->missileCount)
        return 0;
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
    int nVelocity = sub_00000001402E4EE0(nVersion, nMissile, nLevel);
    nVelocity += sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pRecord->nVelocityCalc, nSkill, nLevel);
    sub_00000001401BB980(pUnit, pUnit, nMissile, nVersion, nSkill, nLevel, UNITS_GetOwnerGUID(pUnit), nVelocity);
    return 1;
}
