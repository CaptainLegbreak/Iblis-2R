#include "D2Assert.h"
#include <string.h>

struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrev;                       // 0x08
    int nCommand;                           // 0x10
    int nParam1;                            // 0x14
    int nParam2;                            // 0x18
    int nParam3;                            // 0x1C
    long long nParam4;                      // 0x20
};
struct AiData
{
    int nField00;                           // 0x00
    char unk0x04[0x4C];
    AiCommand* pCommands;                   // 0x50
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    AiData* pAiData;                        // 0x38
};
struct StatListEx
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xB10];
    unsigned int aStateFlags[1];            // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x70];
    StatListEx* pStatListEx;                // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x2D0];
    int nStateCount;                        // 0x2D0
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

struct D2GameStrc;
struct AiParams
{
    AiData* pAiData;                        // 0x00
};
struct Unit_140339860;
struct Node_140339860;
Node_140339860* sub_0000000140339860(void* pGame, Unit_140339860* pUnit);   // 0x0000000140339860
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, AiData* pAiData, int nParam);   // 0x0000000140441530

const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x000000014165ABB0

inline bool STATES_HasFlag(const unsigned int* pFlags, int nState)
{
    return (pFlags[nState >> 5] & g_dwBitMasks[nState & 31]) != 0;
}

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStateCount)
        return 0;
    StatListEx* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx || pStatListEx->dwFlags >= 0)
        return 0;
    return STATES_HasFlag(pStatListEx->aStateFlags, nState);
}

inline AiData* AIGENERAL_GetAiData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiData;
}

inline AiCommand* AIGENERAL_FindCommand(D2UnitStrc* pUnit, int nCommand)
{
    AiData* pAiData = AIGENERAL_GetAiData(pUnit);
    if (!pAiData)
        return nullptr;
    AiCommand* pCommands = pAiData->pCommands;
    if (!pCommands)
        return nullptr;
    AiCommand* pCommand;
pCommand = pCommands->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pCommands)
        pCommand = pCommand->pNext;
    return pCommand->nCommand == nCommand ? pCommand : nullptr;
}

// Think step that ends the monster's state 12 and keeps its command 7 alive: a command that got lost is put back.
// 0x00000001404849A0
void sub_00000001404849A0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiParams* pParams)
{
    AiData* pAiData = pParams->pAiData;
    short nParam1 = 0;
    int nParam2 = 0;
    AiCommand* pCommand = AIGENERAL_FindCommand(pUnit, 7);
    if (pCommand)
    {
        nParam1 = pCommand->nParam1;
        nParam2 = pCommand->nParam2;
    }
    if (STATES_CheckState(pUnit, 12))
    {
        sub_000000014029D1C0(pUnit, 12, 0);
        sub_0000000140441530(pGame, pUnit, pParams->pAiData, pAiData->nField00);
    }
    else
    {
        sub_0000000140441530(pGame, pUnit, pAiData, pAiData->nField00);
    }
    if (!AIGENERAL_FindCommand(pUnit, 7) && nParam1 && nParam2)
    {
        AiCommand tCommand;
        tCommand.nCommand = 7;
        tCommand.nParam1 = nParam1;
        tCommand.nParam2 = nParam2;
        AiCommand* pNew = reinterpret_cast<AiCommand*>(sub_0000000140339860(nullptr, reinterpret_cast<Unit_140339860*>(pUnit)));
        memcpy(&pNew->nCommand, &tCommand.nCommand, 0x18);
        AiData* pUnitData = AIGENERAL_GetAiData(pUnit);
        if (pUnitData)
            pUnitData->pCommands = pNew;
    }
    sub_000000014042C5B0(pGame, pUnit, 1);
}
