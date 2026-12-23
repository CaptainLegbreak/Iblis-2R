#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2PathNodesStrc;
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int nParam1;                            // 0x44
    char unk0x48[0x4];
    int nParam3;                            // 0x4C
    char unk0x50[0x28];
    D2PathNodesStrc* pMapAI;                // 0x78
};
struct D2MonsterDataStrc
{
    char unk0x00[0x12];
    unsigned char nComponent10;             // 0x12
    unsigned char nComponent11;             // 0x13
    char unk0x14[0x24];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct AiCommand
{
    char unk0x00[0x14];
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
};
// A monster put to sleep with its room.
struct D2InactiveMonsterNodeStrc
{
    char unk0x00[0x4];
    char unk0x04[0x14];
    unsigned int nTypeFlags;                // 0x18
    char unk0x1C[0xC];
    D2PathNodesStrc* pMapAI;                // 0x28
    char unk0x30[0x14];
    short nBossHcIdx;                       // 0x44
    char unk0x46[0xE];
    int nCmdParam1;                         // 0x54
    int nCmdParam2;                         // 0x58
};
struct Record_14006CAE0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
    char unk0x34[0x9];
    unsigned char nFlags3D;                 // 0x3D
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
AiCommand* sub_0000000140339B40(D2GameStrc*, D2UnitStrc*, int);   // 0x0000000140339B40
struct D2DataTablesStrc
{
    char unk0x0[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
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

inline unsigned int MONSTERS_CheckFlag(const Record_14006CAE0* pMonStats, unsigned int nMask)
{
    return pMonStats->nFlags3D & nMask;
}
inline bool MONSTERS_HasMapAi(D2GameStrc* pGame, int nClassId)
{
    const Record_14006CAE0* pMonStats = sub_000000014006CAE0(pGame->nItemsTxtVersion, nClassId);
    if (MONSTERS_CheckFlag(pMonStats, 2))
        return true;
    if (MONSTERS_CheckFlag(pMonStats, 1))
        return true;
    return MONSTERS_CheckFlag(pMonStats, 4);
}
inline int MONSTERS_GetBaseId(unsigned char nVersion, int nMonsterId)
{
    const Record_14006CAE0* pMonStats = sub_000000014006CAE0(nVersion, nMonsterId);
    if (pMonStats)
        return pMonStats->nBaseId;
    return nMonsterId;
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}
inline int AIGENERAL_GetAiControlParam1(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (pAiControl)
        return pAiControl->nParam1;
    return 0;
}
inline int AIGENERAL_GetAiControlParam3(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (pAiControl)
        return pAiControl->nParam3;
    return 0;
}
inline unsigned char MONSTERS_GetComponent10(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nComponent10;
    return 0;
}

// Stores what a special monster has to keep when its room goes to sleep.
// 0x000000014037C830
void SUNITINACTIVE_SaveSpecialMonsterParameters(D2GameStrc* pGame, D2UnitStrc* pUnit, D2InactiveMonsterNodeStrc* pNode)
{
    const short nClassId = static_cast<short>(pUnit->dwClassId);
    if (MONSTERS_HasMapAi(pGame, nClassId))
    {
        AiCommand* pAiCmd = sub_0000000140339B40(pGame, pUnit, 7);
        if (pAiCmd && pAiCmd->nTargetType)
        {
            pNode->nCmdParam1 = pAiCmd->nTargetType;
            pNode->nCmdParam2 = pAiCmd->y;
        }
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
        if (pAiControl->pMapAI)
        {
            pNode->pMapAI = pAiControl->pMapAI;
            pAiControl->pMapAI = nullptr;
        }
    }

    if (nClassId == 0x10B || nClassId == 0xF3 || ((pNode->nTypeFlags & 0x800) && pNode->nBossHcIdx == 6))
    {
        AiCommand* pAiCmd = sub_0000000140339B40(pGame, pUnit, 7);
        if (pAiCmd)
        {
            pNode->nCmdParam1 = pAiCmd->nTargetType;
            pNode->nCmdParam2 = pAiCmd->y;
        }
    }

    if (pUnit->dwUnitType == 1)
    {
        const int nBaseId = MONSTERS_GetBaseId(pUnit->nItemsTxtVersion, pUnit->dwClassId);
        if (nBaseId >= 0 && nBaseId < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
        {
            const short nBase = static_cast<short>(nBaseId);
            if (nBase == 0x44)
                pNode->nCmdParam1 = AIGENERAL_GetAiControlParam3(pUnit);
            else if (nBase == 0x21F)
                pNode->nCmdParam1 = AIGENERAL_GetAiControlParam1(pUnit);
        }
    }

    if (nClassId == 0x138)
        pNode->nCmdParam1 = MONSTERS_GetComponent10(pUnit);
    else if (nClassId == 0x137)
        pNode->nCmdParam1 = MONSTERS_GetComponent10(pUnit);
}
