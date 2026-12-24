// Adapted from Iblis-Codex SKILLS_SrvDo025_Enchant (1.14d, Source/D2Game/SKILLS/SkillSor.cpp).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char gap00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    char gap10[0x28];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
};

struct D2GameStrc
{
    char gap00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2SkillsTxt
{
    char gap00[0x74];
    short wAuraStat[6];                     // 0x74
    unsigned int dwAuraLenCalc;             // 0x80
    unsigned int dwAuraRangeCalc;           // 0x84
    unsigned int dwAuraStatCalc[6];         // 0x88
    short wAuraState;                       // 0xA0
};

struct D2DataTablesStrc
{
    char gap000[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
    char gap2D4[0xFC4];
    int nItemStatCostTxtRecordCount;        // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

typedef void (*StatListRemoveFunc)(D2UnitStrc* pUnit, int nState, void* pStatList);
struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    StatListRemoveFunc pStateRemoveCallback; // 0x28
};

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Game;
struct Unit;
struct Object_1401B5340;
struct StatList;
struct Unit14020F2F0;
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
void Validate(Game* pGame, Unit* pUnit);                                       // 0x000000014032D070
// Argument 0 of 0x14032E720 is never read, so the link dropped it, and what the original passed is not known: the nullptr stands for it.
int sub_000000014032E720(void* pUnused, D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x000000014032E720
int SKILLS_EvaluateSkillFormula(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x000000014028D240
void* ApplyState(D2CurseStrc* pCurse);                                        // 0x0000000140363230
// iblis: differs the call uses the returned stat-list pointer and the local curse layout
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer); // 0x000000014020E3E0
void sub_0000000140255720(Unit14020F2F0* pUnit, int nState);                  // 0x0000000140255720

inline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Validate(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit));
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    auto word = reinterpret_cast<unsigned long long>(pPath->pTargetUnit);
    return reinterpret_cast<D2UnitStrc*>(word != reinterpret_cast<unsigned long long>(pUnit) ? word : 0);
}

// 0x00000001403FA0D0
int SKILLS_SrvDo025_Enchant(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxtRecord)
        return 0;

    if (pSkillsTxtRecord->wAuraStat[0] < -1)
        return 0;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    if (pSkillsTxtRecord->wAuraStat[0] >= pDataTables->nItemStatCostTxtRecordCount
        || pSkillsTxtRecord->wAuraState < 0 || pSkillsTxtRecord->wAuraState >= pDataTables->nStatesTxtRecordCount)
        return 0;

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget && !sub_000000014032E720(nullptr, pUnit, pTarget))
        pTarget = pUnit;
    if (!pTarget)
        pTarget = pUnit;

    const int nAuraLen = pSkillsTxtRecord->dwAuraLenCalc;
    D2CurseStrc curse = {};
    curse.pUnit = pUnit;
    curse.pTarget = pTarget;
    curse.nSkill = nSkillId;
    curse.nSkillLevel = nSkillLevel;
    curse.nDuration = SKILLS_EvaluateSkillFormula(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nAuraLen, nSkillId, nSkillLevel);
    curse.nState = pSkillsTxtRecord->wAuraState;
    curse.nStat = -1;

    StatList* pStatList = reinterpret_cast<StatList*>(ApplyState(&curse));
    if (!pStatList)
        return 0;

    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxtRecord->wAuraStat[i] >= 0 && pSkillsTxtRecord->wAuraStat[i] < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
        {
            const int nValue = SKILLS_EvaluateSkillFormula(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), (int)pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
            if (nValue)
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, pSkillsTxtRecord->wAuraStat[i], nValue, 0);
        }
    }

    sub_0000000140255720(reinterpret_cast<Unit14020F2F0*>(pTarget), pSkillsTxtRecord->wAuraState);
    return 1;
}
