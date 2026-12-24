// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    char unk0x00[0x124];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x4];
    int nCastId;                            // 0x12C
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250EA0(D2StatListStrc* pStatList, int nLayerStatId, Record_1400F94C0* pItemStatCost);   // 0x0000000140250EA0
int sub_0000000140254220(unsigned char nVersion, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254220
struct D2SkillsTxt
{
    char unk0x00[0x80];
    int dwAuraLenCalc;                      // 0x80
    char unk0x84[0x1C];
    short nAuraSourceState;                 // 0xA0
    short nAuraState;                       // 0xA2
    short nAuraEvents[4];                   // 0xA4
    short nAuraEventFuncs[4];               // 0xAC
};
D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkillId);   // 0x000000014006CD90
struct StateListParams_1403AEF40
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nExpireFrame;                       // 0x1C
    int nFlags;                             // 0x20
    int nState;                             // 0x24
    void* pfnRemove;                        // 0x28
};
struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nStatesTxtRecordCount;                      // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_00000001403B04B0(D2UnitStrc* pUnit, int nState, int nArg3);   // 0x00000001403B04B0
D2StatListStrc* sub_00000001403AEF40(StateListParams_1403AEF40* pParams);   // 0x00000001403AEF40
void sub_0000000140466D20(D2UnitStrc* pUnit, D2StatListStrc* pStatList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140466D20
void sub_0000000140466EB0(D2UnitStrc* pUnit, D2StatListStrc* pStatList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140466EB0
void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nArg6, int nState, void* pArg8, const short* pAuraEvents, const short* pAuraEventFuncs, int nCount);   // 0x00000001403B6D00
void sub_000000014029D440(D2UnitStrc* pUnit, int nState);   // 0x000000014029D440
void sub_00000001403AEE60(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001403AEE60

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

inline int DATATBLS_GetStatesTxtRecordCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount;
}

inline unsigned int UNITS_GetCastId(D2UnitStrc* pUnit) { unsigned unsigned int nId = -1; if (pUnit) nId = pUnit->nCastId; return nId; }

inline int STATLIST_GetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pItemStatCost = sub_00000001400F94C0(nVersion, nStatId);
    if (!pItemStatCost)
        return 0;
    return sub_0000000140250EA0(pStatList, (nStatId << 16) + nLayer, pItemStatCost);
}

inline int STATLIST_GetCastId(unsigned char nVersion, D2StatListStrc* pStatList, int nDefault)
{
    const int nCastId = STATLIST_GetStatValue(nVersion, pStatList, 0xCA, 0);
    return nCastId ? nCastId : nDefault;
}

// A timed buff on the caster itself: it carries the skill's aura and passive stats and registers its aura events.
// 0x0000000140443B00
int SKILLS_SrvDo018_DefensiveBuff(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= DATATBLS_GetStatesTxtRecordCount(pGame->nItemsTxtVersion))
        return 0;
    UNITS_SetFlagEx(pUnit, 0x40);
    sub_00000001403B04B0(pUnit, pSkillsTxtRecord->nAuraSourceState, 1);
    StateListParams_1403AEF40 tParams;
    tParams.nFlags = 0;
    tParams.pUnit = pUnit;
    tParams.pTarget = pUnit;
    tParams.nSkillId = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    tParams.nExpireFrame = -1;
    tParams.nState = pSkillsTxtRecord->nAuraSourceState;
    tParams.pfnRemove = sub_00000001403AEE60;
    D2StatListStrc* pStatList = sub_00000001403AEF40(&tParams);
    if (!pStatList)
        return 0;
    sub_0000000140466D20(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    sub_0000000140466EB0(pUnit, pStatList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    sub_0000000140254220(pGame->nItemsTxtVersion, pStatList, 0x15E, nSkillId, 0);
    sub_0000000140254220(pGame->nItemsTxtVersion, pStatList, 0x15F, nSkillLevel, 0);
    const int nCastId = STATLIST_GetCastId(pGame->nItemsTxtVersion, pStatList, UNITS_GetCastId(pUnit));
    sub_0000000140254220(pGame->nItemsTxtVersion, pStatList, 0xCA, nCastId, 0);
    sub_00000001403B6D00(pGame, pUnit, nSkillId, nSkillLevel, nCastId, 1, pSkillsTxtRecord->nAuraSourceState, nullptr, pSkillsTxtRecord->nAuraEvents, pSkillsTxtRecord->nAuraEventFuncs, 4);
    sub_000000014029D440(pUnit, pSkillsTxtRecord->nAuraSourceState);
    return 1;
}
