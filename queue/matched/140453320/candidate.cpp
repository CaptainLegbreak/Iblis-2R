// iblis: std:c++17
#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Array_1400AD4E0;
struct D2UnitStrc;
struct D2UnitIdArrayStrc
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;

    void PushBack(const int& nItem);
};
struct D2AiControlStrc
{
    char unk0x00[0x14];
    int nMode;                           // 0x14
    char unk0x18[0x20];
    unsigned short nFlagA : 1;              // 0x38
    unsigned short nFlagB : 1;
    unsigned short nFlagsRest : 14;
    char unk0x3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                        // 0x68
    int dwOwnerTypeEx;                        // 0x6C
    char unk0x70[0x18];
    D2UnitIdArrayStrc aMinions;             // 0x88
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    char unk0x40[0x8];
    void* pField48;                         // 0x48
};
struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int dwUnitId;                           // 0x008
    char unk0x0C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                  // 0x124
};
struct D2SkillsTxt
{
    char unk0x000[0xA2];
    short wAuraTargetState;                 // 0x0A2
    char unk0xA4[0x248];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11E8];
    D2SkillsTxt* pRecords_11E8;                // 0x11E8
    unsigned long long nSkillsTxtCount;     // 0x11F0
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

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
void sub_0000000140339C50(D2UnitStrc* pUnit);   // 0x0000000140339C50
void sub_0000000140339DC0(D2UnitStrc* pUnit);   // 0x0000000140339DC0
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit140255130;
void Gfx(Unit140255130* pUnit, int nState);   // 0x000000014029D440

inline void D2UnitIdArrayStrc::PushBack(const int& nItem)
{
    const long long nIndex = &nItem - pData;
    if (nCount == nCapacity)
        sub_00000001400AD4E0(reinterpret_cast<Array_1400AD4E0*>(this), nCapacity + 1);
    int* pNew = pData + nCount;
    if (static_cast<unsigned long long>(nIndex) < nCount)
        *pNew = pData[nIndex];
    else
        *pNew = nItem;
    ++nCount;
}

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    int nUnitType = 6;
    if (pUnit)
    {
        nUnitType = pUnit->dwUnitType;
    }
    return nUnitType;
}

inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->dwUnitId;
    return nUnitId;
}

inline void AIGENERAL_FreeMinion(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (pOwner && pOwner->dwUnitType == 1)
    {
        if (pOwner == pUnit)
            sub_0000000140339DC0(pUnit);
        else
            sub_0000000140339C50(pUnit);
    }
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
    {
        return nullptr;
    }
    return pUnit->pMonsterData->pAiControl;
}

inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nOwnerId, int nOwnerType)
{
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        pAiControl->nFlagA = 0;
        pAiControl->nFlagB = 0;
        pAiControl->dwOwnerGUIDEx = nOwnerId;
        pAiControl->dwOwnerTypeEx = nOwnerType;
        pAiControl->pGame = pGame;
    }
}

inline void AIGENERAL_SetField14(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        if (pAiControl)
            pAiControl->nMode = 1;
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3);
    return pUnit->pDynamicPath;
}

inline D2SkillsTxt* DATATBLS_GetSkillsTxtRecord(unsigned char nVersion, unsigned long long nSkillId)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    return nSkillId < pTables->nSkillsTxtCount ? &pTables->pRecords_11E8[nSkillId] : nullptr;
}

// Gives a monster to a new owner: it leaves the old one, joins the new one's list, turns to their side and shows it.
// 0x0000000140453320
void sub_0000000140453320(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit)
{
    AIGENERAL_FreeMinion(pUnit);
    AIGENERAL_SetOwnerData(pGame, pUnit, !pOwner ? 0xFFFFFFFF : pOwner->dwUnitId, !pOwner ? 6 : pOwner->dwUnitType);
    AIGENERAL_SetField14(pUnit);
    D2AiControlStrc* pOwnerControl = AIGENERAL_GetAiControl(pOwner);
    if (pOwnerControl)
        pOwnerControl->aMinions.PushBack(UNITS_GetUnitId(pUnit));
    if (pUnit)
        pUnit->dwFlagEx |= 0x80000000;
    sub_0000000140379F40(pUnit, 2, 1);
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        if (pUnit->pMonsterData)
            pUnit->pMonsterData->pField48 = nullptr;
    }
    UNITS_GetDynamicPath(pUnit)->pTargetUnit = nullptr;
    D2SkillsTxt* pRecords_11E8 = DATATBLS_GetSkillsTxtRecord(pGame->nItemsTxtVersion, 382);
    if (!pRecords_11E8)
        return;
    const int nState = pRecords_11E8->wAuraTargetState;
    if (nState < 0)
        return;
    sub_000000014029D1C0(pUnit, nState, 1);
    Gfx(reinterpret_cast<Unit140255130*>(pUnit), nState);
}
