// Adapted from Iblis-Codex SKILLS_SrvDo002_Kick_PowerStrike_MonIceSpear_Impale_Bash_Stun_Concentrate_BearSmite_Vengeance_Berserk_FireClaws (1.14d, Source/D2Game/SKILLS/Skills.cpp), with D2R offsets from the target disassembly.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char pad[0x70];
    D2UnitStrc* pTarget;                    // 0x70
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
    unsigned int dwAuraLenCalc;             // 0x80
    char pad84[0xa0 - 0x84];
    short nAuraState;                       // 0xa0
    short wAuraTargetState;                 // 0xa2
};

struct D2DataTablesStrc
{
    char pad00[0x2d0];
    int nStatesTxtRecordCount;              // 0x2d0
    char pad2D4[0x1268 - 0x2D4];
    int nOverlayTxtRecordCount;             // 0x1268
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nVersion, int nSkillId);   // 0x000000014006CD90
void* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
void* sub_0000000140253420(unsigned int nFilter, unsigned int nTimeout, int nUnitType, int nUnitId);   // 0x0000000140253420
void sub_0000000140253E30(D2UnitStrc* pUnit, void* pStatList, int nFlag);   // 0x0000000140253E30
void sub_0000000140255AD0(void* pStatList, void* pCallback);   // 0x0000000140255AD0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_0000000140466D20(D2UnitStrc* pUnit, void* pStatList, D2SkillsTxt* pRecord, int nSkillId, int nSkillLevel);   // 0x0000000140466D20
int sub_00000001403AECE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, bool* pResult);   // 0x00000001403AECE0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
void sub_0000000140281300(D2UnitStrc* pUnit, int nOverlay, int nUnused);   // 0x0000000140281300
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nExpireFrame, int a5, int a6, int a7, int a8);   // 0x0000000140336310
void sub_00000001403AEE60(D2UnitStrc* pUnit, int nState, void* pStatList);   // 0x00000001403AEE60

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001403B12D0
int SKILLS_SrvDo002_Kick_PowerStrike_MonIceSpear_Impale_Bash_Stun_Concentrate_BearSmite_Vengeance_Berserk_FireClaws(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pRecord = SKILLS_GetSkillsTxtRecord(pGame->version, nSkillId);
    if (!pRecord)
        return 0;

    if (pRecord->nAuraState > 0 && pRecord->nAuraState < DATATBLS_GetDataTables(pGame->version)->nStatesTxtRecordCount)
    {
        void* pStatList = sub_0000000140254A60(pUnit, pRecord->nAuraState);
        if (!pStatList)
        {
            const int nUnitGUID = pUnit ? pUnit->dwUnitId : -1;
            const int nUnitType = pUnit ? pUnit->dwUnitType : 6;
            pStatList = sub_0000000140253420(4u, 0, nUnitType, nUnitGUID);
            if (!pStatList)
                return 1;
            *reinterpret_cast<int*>(reinterpret_cast<char*>(pStatList) + 0x20) = pRecord->nAuraState;
            sub_0000000140253E30(pUnit, pStatList, 1);
            sub_0000000140255AD0(pStatList, (void*)&sub_00000001403AEE60);
        }
        sub_000000014029D1C0(pUnit, pRecord->nAuraState, 1);
        sub_0000000140466D20(pUnit, pStatList, pRecord, nSkillId, nSkillLevel);
    }

    bool bResult = false;
    if (!sub_00000001403AECE0(pGame, pUnit, 0, &bResult))
        return 0;

    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = pUnit->pDynamicPath ? pUnit->pDynamicPath->pTarget : nullptr;
    if (pTarget == pUnit)
        pTarget = nullptr;
    if (!bResult || !pTarget)
        return 1;

    if (pRecord->wSrvOverlay > 0 && pRecord->wSrvOverlay <= DATATBLS_GetDataTables(pGame->version)->nOverlayTxtRecordCount)
        sub_0000000140281300(pTarget, pRecord->wSrvOverlay, 0);

    if (pRecord->wAuraTargetState >= 0 && pRecord->wAuraTargetState < DATATBLS_GetDataTables(pGame->version)->nStatesTxtRecordCount)
    {
        int nFormula = sub_00000001402C1610(pGame->version, pUnit, pRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
        const int nLength = nFormula < 1 ? 1 : nFormula;
        const int nExpireFrame = pGame->dwGameFrame + nLength;
        void* pStatList = sub_0000000140254A60(pTarget, pRecord->wAuraTargetState);
        if (!pStatList)
        {
            const int nUnitGUID = pTarget ? pTarget->dwUnitId : -1;
            const int nUnitType = pTarget ? pTarget->dwUnitType : 6;
            pStatList = sub_0000000140253420(2u, nExpireFrame, nUnitType, nUnitGUID);
            if (!pStatList)
                return 1;
        }
        sub_0000000140336310(pGame, pTarget, 0xC, nExpireFrame, 0, 0, 0, 0);
        sub_000000014029D1C0(pTarget, pRecord->wAuraTargetState, 1);
        *reinterpret_cast<int*>(reinterpret_cast<char*>(pStatList) + 0x20) = pRecord->wAuraTargetState;
        sub_0000000140253E30(pTarget, pStatList, 1);
        sub_0000000140255AD0(pStatList, (void*)&sub_00000001403AEE60);
        sub_0000000140466D20(pTarget, pStatList, pRecord, nSkillId, nSkillLevel);
    }

    return 1;
}
