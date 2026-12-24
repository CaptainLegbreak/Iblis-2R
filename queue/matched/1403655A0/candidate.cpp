// Adapted from Iblis-Codex SKILLS_SrvDo002_Kick_PowerStrike_MonIceSpear_Impale_Bash_Stun_Concentrate_BearSmite_Vengeance_Berserk_FireClaws (1.14d, Source/D2Game/SKILLS/Skills.cpp), with D2R offsets from the target disassembly.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc
{
    char pad00[0x20];
    int nState;                             // 0x20
};

struct D2DynamicPathStrc
{
    char pad[0x70];
    D2UnitStrc* pTargetUnit;                    // 0x70
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char pad0C[0x38 - 0x0C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        void* pPath;
    };                                      // 0x38
};

struct D2GameStrc
{
    char pad00[0x106];
    unsigned char version;                  // 0x106
    char pad107[0x170 - 0x107];
    int dwGameFrame;                        // 0x170
};

struct D2SkillsTxt
{
    char pad00[0x6e];
    short wSrvOverlay;                      // 0x6e
    char pad70[0x80 - 0x70];
    int dwAuraLenCalc;             // 0x80
    char pad84[0xa0 - 0x84];
    short wAuraState;                       // 0xa0
    short wAuraTargetState;                 // 0xa2
};

struct D2DataTablesStrc
{
    char pad00[0x2d0];
    int nStatesTxtRecordCount;              // 0x2d0
    char pad2D4[0x1268 - 0x2D4];
    int nRecords_1268;             // 0x1268
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object, seen through the types this unit names
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int nFlag);   // 0x000000014020DFF0
void sub_0000000140255AD0(D2StatListStrc* pStatList, void (*pfnRemove)(D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_000000014041B5C0(D2UnitStrc* pUnit, D2StatListStrc* pStatList, D2SkillsTxt* pRecord, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140362FD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, bool* pResult);   // 0x0000000140362FD0
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014023A360
// iblis: differs its third argument is left out: the link dropped it and no code sets it here
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nExpireFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x00000001402EC000
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140363150
// iblis: differs the same object, seen through the types this unit names

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001403655A0
int SKILLS_SrvDo002_Kick_PowerStrike_MonIceSpear_Impale_Bash_Stun_Concentrate_BearSmite_Vengeance_Berserk_FireClaws(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pRecord = SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pRecord)
        return 0;

    if (pRecord->wAuraState > 0 && pRecord->wAuraState < DATATBLS_GetDataTables(pGame->version)->nStatesTxtRecordCount)
    {
        D2StatListStrc* pStatList = sub_000000014020EC20(pUnit, pRecord->wAuraState);
        if (!pStatList)
        {
            const unsigned int nUnitGUID = !pUnit ? 0xFFFFFFFF : pUnit->dwUnitId;
            const int nUnitType = !pUnit ? 6 : pUnit->dwUnitType;
            pStatList = AllocState(4u, 0, nUnitType, nUnitGUID);
            if (!pStatList)
                return 1;
            pStatList->nState = pRecord->wAuraState;
            Merge(pUnit, pStatList, 1);
            sub_0000000140255AD0(pStatList, reinterpret_cast<void (*)(D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives));
        }
        sub_00000001402554A0(pUnit, pRecord->wAuraState, 1);
        sub_000000014041B5C0(pUnit, pStatList, pRecord, nSkillId, nSkillLevel);
    }

    bool bResult = false;
    if (!sub_0000000140362FD0(pGame, pUnit, 0, &bResult))
        return 0;

    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTargetUnit = pUnit->pDynamicPath ? pUnit->pDynamicPath->pTargetUnit : nullptr;
    if (pTargetUnit == pUnit)
        pTargetUnit = nullptr;
    if (!bResult || !pTargetUnit)
        return 1;

    if (pRecord->wSrvOverlay > 0 && pRecord->wSrvOverlay <= DATATBLS_GetDataTables(pGame->version)->nRecords_1268)
        UNITS_SetOverlay(pTargetUnit, pRecord->wSrvOverlay);

    if (pRecord->wAuraTargetState >= 0 && pRecord->wAuraTargetState < DATATBLS_GetDataTables(pGame->version)->nStatesTxtRecordCount)
    {
        int nFormula = sub_000000014028D240(pGame->version, pUnit, pRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
        const int nLength = nFormula < 1 ? 1 : nFormula;
        const int nExpireFrame = pGame->dwGameFrame + nLength;
        D2StatListStrc* pStatList = sub_000000014020EC20(pTargetUnit, pRecord->wAuraTargetState);
        if (!pStatList)
        {
            const unsigned int nUnitGUID = !pTargetUnit ? 0xFFFFFFFF : pTargetUnit->dwUnitId;
            const int nUnitType = !pTargetUnit ? 6 : pTargetUnit->dwUnitType;
            pStatList = AllocState(2u, nExpireFrame, nUnitType, nUnitGUID);
            if (!pStatList)
                return 1;
        }
        Event(pGame, pTargetUnit, 0xC, nExpireFrame, nullptr, 0, 0, 0);
        sub_00000001402554A0(pTargetUnit, pRecord->wAuraTargetState, 1);
        pStatList->nState = pRecord->wAuraTargetState;
        Merge(pTargetUnit, pStatList, 1);
        sub_0000000140255AD0(pStatList, reinterpret_cast<void (*)(D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives));
        sub_000000014041B5C0(pTargetUnit, pStatList, pRecord, nSkillId, nSkillLevel);
    }

    return 1;
}
