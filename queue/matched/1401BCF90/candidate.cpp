#include "D2Assert.h"
extern "C" float ceilf(float);   // 0x0000000141518C38

struct GameSettings_1401BCF90
{
    char unk0x00[0x0C];
    unsigned int nFrameTime;                // 0x0C
};
extern GameSettings_1401BCF90* g_0000000141D22448;   // 0x0000000141D22448
// iblis: differs the parameters the caller really passes, and types of this unit

struct MissileData_1401BCF90
{
    char unk0x00[0x14];
    float fTimeLeft;                        // 0x14
};

struct D2UnitStrc_1401BCF90
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char unk0x08[8];
    MissileData_1401BCF90* pMissileData;    // 0x10
    char unk0x18[0x10C];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    int nCastId;                            // 0x12C
    char unk0x130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};

struct D2SkillsTxt_1401BCF90
{
    char unk0x00[0xA0];
    short nAuraTargetState;                 // 0xA0
    char unk0xA2[0x9E];
    short anCltMissile[4];                  // 0x140
    char unk0x148[0x50];
    int nParamCalc;                         // 0x198
};

struct D2DataTablesStrc_1401BCF90
{
    char unk0x00[0x1128];
    int nMissilesTxtRecordCount;            // 0x1128
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc_1401BCF90* pDataTables;   // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct StateRemoveFunction_1401BCF90
{
    void* const* pVTable;                   // 0x00
    void* apUnused[4];                      // 0x08

    StateRemoveFunction_1401BCF90();
};
extern void* const g_0000000141635870[];   // 0x0000000141635870
inline StateRemoveFunction_1401BCF90::StateRemoveFunction_1401BCF90()
{
    pVTable = g_0000000141635870;
}

D2SkillsTxt_1401BCF90* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_000000014024F140(unsigned char nVersion, D2UnitStrc_1401BCF90* pUnit, int nSkillId, int nSkillLevel, const short* pMissiles, int nCount);   // 0x000000014024F140
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc_1401BCF90* pUnit, int nOffset, int nSkillId, int nSkillLevel);   // 0x000000014028D240
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_00000001401856C0(D2UnitStrc_1401BCF90* pUnit, int nValue);   // 0x00000001401856C0
// iblis: differs the parameters the caller really passes, and types of this unit
D2UnitStrc_1401BCF90* sub_0000000140180C50(D2UnitStrc_1401BCF90* pUnit, int nMissile, int nSkillId, int nSkillLevel, int nCastId);   // 0x0000000140180C50
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_0000000140185C60(void* pContext, D2UnitStrc_1401BCF90* pUnit, int nState);   // 0x0000000140185C60
// iblis: differs the parameters the caller really passes, and types of this unit
bool sub_000000014024F200(D2UnitStrc_1401BCF90* pUnit, D2UnitStrc_1401BCF90* pMissile, int nValue, int nState, int nFrame, int nExpireFrame,
    void (*pfRemove)(void*, D2UnitStrc_1401BCF90*, int), StateRemoveFunction_1401BCF90* pFunction);   // 0x000000014024F200

inline unsigned char UNITS_GetVersion(const D2UnitStrc_1401BCF90* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline unsigned int UNITS_GetCastId(const D2UnitStrc_1401BCF90* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->nCastId;
}

inline D2DataTablesStrc_1401BCF90* DATATBLS_Get(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int DATATBLS_GetMissileCount(unsigned char nVersion)
{
    return DATATBLS_Get(nVersion)->nMissilesTxtRecordCount;
}

inline int MISSILE_GetFramesLeft(const D2UnitStrc_1401BCF90* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != 3)
        return 0;
    const MissileData_1401BCF90* pData = pMissile->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->fTimeLeft / 40.0f);
}

inline int CLIENT_GetFrame()
{
    return g_0000000141D22448->nFrameTime / 40;
}

// Throws the skill's missile and ties it to the state that the skill sets.
// 0x00000001401BCF90
int sub_00000001401BCF90(D2UnitStrc_1401BCF90* pUnit, int nSkillId, int nSkillLevel)
{
    unsigned char nVersion = UNITS_GetVersion(pUnit);
    D2SkillsTxt_1401BCF90* pRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    int nMissile = sub_000000014024F140(nVersion, pUnit, nSkillId, nSkillLevel, pRecord->anCltMissile, 4);
    if (nMissile < 0 || nMissile >= DATATBLS_GetMissileCount(nVersion))
        return 0;
    if (pUnit)
        pUnit->dwFlags |= 0x40;
    if (!sub_00000001401856C0(pUnit, nMissile))
        return 0;
    D2UnitStrc_1401BCF90* pMissile = sub_0000000140180C50(pUnit, nMissile, nSkillId, nSkillLevel, UNITS_GetCastId(pUnit));
    if (!pMissile)
        return 0;
    int nValue = sub_000000014028D240(nVersion, pUnit, pRecord->nParamCalc, nSkillId, nSkillLevel);
    int nExpire = MISSILE_GetFramesLeft(pMissile);
    int nState = pRecord->nAuraTargetState;
    StateRemoveFunction_1401BCF90 tRemove;
    sub_000000014024F200(pUnit, pMissile, nValue, nState, CLIENT_GetFrame(), nExpire, sub_0000000140185C60, &tRemove);
    return 1;
}
