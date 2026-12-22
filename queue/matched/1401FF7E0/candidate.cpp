#include "D2Assert.h"

struct D2UnitStrc
{
    char unk0x000[0x124];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                 // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560
{
    char unk0x000[0x16C];
    int clientCalc;                         // 0x16C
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

// Fires the skill's missile from the unit as its own, and leaves the unit's flag 0x40 as it was.
// 0x00000001401FF7E0
int sub_00000001401FF7E0(D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    D2UnitStrc*& rUnit = pUnit;
    if (!rUnit || !(rUnit->secondaryFlags & 0x20000000))
        return 1;
    unsigned char nVersion = UNITS_GetVersion(rUnit);
    unsigned int dwOldFlags = rUnit->dwFlagEx;
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkill);
    if (!pRecord)
        return 0;
    const int nMissile = sub_0000000140200DF0(rUnit, nSkill);
    if (nMissile < 0 || nMissile >= DATATBLS_Get(nVersion)->missileCount)
        return 0;
    rUnit->dwFlagEx |= 0x40;
    int nVelocity = sub_00000001402E4EE0(nVersion, nMissile, nLevel);
    nVelocity += sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(rUnit), pRecord->clientCalc, nSkill, nLevel);
    sub_00000001401BB980(rUnit, rUnit, nMissile, (unsigned char)nLevel /* unused by the callee */, nSkill, nLevel, UNITS_GetOwnerGUID(rUnit), nVelocity);
    if (dwOldFlags & 0x40)
        rUnit->dwFlagEx |= 0x40;
    else
        rUnit->dwFlagEx &= ~0x40u;
    return 1;
}
