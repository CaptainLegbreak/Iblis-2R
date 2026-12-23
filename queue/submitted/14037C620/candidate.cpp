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
inline void AIGENERAL_SetAiControlParam1(D2UnitStrc* pUnit, int nValue)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (pAiControl)
        pAiControl->nParam1 = nValue;
}
inline void AIGENERAL_SetAiControlParam3(D2UnitStrc* pUnit, int nValue)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (pAiControl)
        pAiControl->nParam3 = nValue;
}
struct ByteValue
{
    unsigned char n;
    __forceinline ByteValue(unsigned char x) : n(x) {}
};
inline void MONSTERS_SetComponent10(D2UnitStrc* pUnit, ByteValue nValue)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nComponent10 = nValue.n;
}
inline void MONSTERS_SetComponent11(D2UnitStrc* pUnit, ByteValue nValue)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nComponent11 = nValue.n;
}


// A pointer held in a struct of its own (non-original).
struct HeldAiControl
{
    D2AiControlStrc* p;
};

// Gives a monster that wakes up what it had stored when its room went to sleep.
// 0x000000014037C620
void SUNITINACTIVE_RestoreSpecialMonsterParameters(D2GameStrc* pGame, D2UnitStrc* pUnit, D2InactiveMonsterNodeStrc* pNode)
{
    const short nClassId = static_cast<short>(pUnit->dwClassId);
    if (MONSTERS_HasMapAi(pGame, nClassId))
    {
        AiCommand* pAiCmd = sub_0000000140339B40(pGame, pUnit, 7);
        if (pAiCmd)
        {
            pAiCmd->nTargetType = pNode->nCmdParam1;
            pAiCmd->y = pNode->nCmdParam2;
        }
        HeldAiControl tHeld;
        tHeld.p = AIGENERAL_GetAiControl(pUnit);
        D2AiControlStrc* pAiControl = tHeld.p;
        if (pNode->pMapAI)
        {
            pAiControl->pMapAI = pNode->pMapAI;
            pNode->pMapAI = nullptr;
        }
    }

    if (nClassId == 0x10B || nClassId == 0xF3 || ((pNode->nTypeFlags & 0x800) && pNode->nBossHcIdx == 6))
    {
        if (pNode->nCmdParam1 || pNode->nCmdParam2)
        {
            AiCommand* pAiCmd = sub_0000000140339B40(pGame, pUnit, 7);
            if (pAiCmd)
            {
                pAiCmd->nTargetType = pNode->nCmdParam1;
                pAiCmd->y = pNode->nCmdParam2;
            }
        }
    }

    if (pUnit->dwUnitType == 1)
    {
        const int nBaseId = MONSTERS_GetBaseId(pUnit->nItemsTxtVersion, pUnit->dwClassId);
        if (nBaseId >= 0 && nBaseId < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
        {
            const short nBase = static_cast<short>(nBaseId);
            if (nBase == 0x44)
                AIGENERAL_SetAiControlParam3(pUnit, pNode->nCmdParam1);
            else if (nBase == 0x21F)
                AIGENERAL_SetAiControlParam1(pUnit, pNode->nCmdParam1);
        }
    }

    if (nClassId == 0x138)
    {
        const unsigned char nValue = static_cast<unsigned char>(pNode->nCmdParam1);
        MONSTERS_SetComponent10(pUnit, nValue);
        MONSTERS_SetComponent11(pUnit, nValue);
    }
    else if (nClassId == 0x137)
    {
        const unsigned char nValue = static_cast<unsigned char>(pNode->nCmdParam1);
        for (int nOnce = 1; nOnce; --nOnce)   // non-original, no code
        {
        }
        MONSTERS_SetComponent10(pUnit, nValue);
    }
}
