#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0x102C];
    int nRecords_1300;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

struct Record_1401B75D0
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

// The body of 0x000000014029D1C0 for a state that is turned on.
__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetItemsTxtVersion(pUnit))->nStatesTxtRecordCount)
        return;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nItemsTxtVersion;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_00000001402AA2B0(pUnit);
}

struct Record_1401B7560
{
    char unk0x00[0x6E];
    short wTgtOverlay;                      // 0x6E
    char unk0x70[0x10];
    int dwAuraLenCalc;                      // 0x80
    char unk0x84[0x1C];
    short nState;                 // 0xA0
    char unk0xA2[0x70];
    signed char nPetType;                   // 0x112
    char unk0x113[0x7D];
    int nCalc0x190;                         // 0x190
};
struct StateListParams
{
    D2UnitStrc* pCaster;                    // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                            // 0x18
    int unk0x1C;                            // 0x1C
    int unk0x20;                            // 0x20
    int nState;                             // 0x24
    void* unk0x28;                          // 0x28
};
struct WarlockRestoreContext
{
    D2UnitStrc* pSource;                    // 0x00
    const Record_1401B7560* pSkillsTxt;          // 0x08
    int nHealPercent;                       // 0x10
    int nOverlayId;                         // 0x14
    StateListParams tStateList;             // 0x18
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Object_1402019A0;
struct Game;
struct Unit;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_0000000140455850_HealAndApplyState(D2GameStrc* pGame, D2UnitStrc* pCaster, D2UnitStrc* pTarget, WarlockRestoreContext* pContext);   // 0x0000000140455850
void sub_0000000140365260(Game* pGame, Unit* pUnit, void* pfCallback, void* pContext);   // 0x0000000140365260
void sub_00000001403653F0(Game* pGame, Unit* pUnit, void* pfCallback, void* pContext, int nPetType);   // 0x00000001403653F0

// Heals the caster's pets of the skill's kind, or all of them, by the target's worth and gives them the skill's state, then marks the
// target with state 104.
// 0x0000000140455B80
int sub_0000000140455B80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    const Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const int nHealPercent = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nCalc0x190, nSkillId, nSkillLevel);
    WarlockRestoreContext tContext;
    tContext.pSource = pTarget;
    tContext.pSkillsTxt = pSkillsTxt;
    tContext.nHealPercent = nHealPercent;
    tContext.tStateList = {};
    tContext.nOverlayId = pSkillsTxt->wTgtOverlay;
    tContext.tStateList.nState = pSkillsTxt->nState;
    if (tContext.tStateList.nState >= 0 && tContext.tStateList.nState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
    {
        tContext.tStateList.pCaster = pUnit;
        tContext.tStateList.pTarget = nullptr;
        tContext.tStateList.nSkillId = nSkillId;
        tContext.tStateList.nSkillLevel = nSkillLevel;
        tContext.tStateList.nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwAuraLenCalc, nSkillId, nSkillLevel);
        tContext.tStateList.unk0x1C = -1;
        tContext.tStateList.unk0x20 = 0;
        tContext.tStateList.nState = pSkillsTxt->nState;
    }
    const int nPetType = pSkillsTxt->nPetType;
    if (nPetType > 0 && nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nRecords_1300)
        sub_00000001403653F0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), reinterpret_cast<void*>(sub_0000000140455850_HealAndApplyState), &tContext, nPetType);
    else
        sub_0000000140365260(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), reinterpret_cast<void*>(sub_0000000140455850_HealAndApplyState), &tContext);
    STATES_ToggleStateOn(pTarget, 104);
    return 1;
}
