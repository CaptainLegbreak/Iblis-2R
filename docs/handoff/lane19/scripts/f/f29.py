import sys; sys.path.insert(0,'/home/claude/s')
_c29=sys.argv; sys.argv=['f28.py','NONE']
exec(open('/home/claude/s/f/f28.py').read())
sys.argv=_c29; W=sys.argv[1:]
VM='''struct Record_14006CAE0
{
    char unk0x00[0x86];
    unsigned char size;                     // 0x86
    char unk0x87[0x1FC - 0x87];
};
struct D2DataTablesStrc
{
    char unk0x000[0xF90];
    Record_14006CAE0* pMonStatsTxt;         // 0xF90
    unsigned long long nMonStatsTxtRecordCount;   // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
@DF@ D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int DATATBLS_GetMonsterChainInfo(unsigned char nVersion, int nMonsterId)
{
@CI@
}
inline int SKILLDESC_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = (int)DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount;
    return @VN@;
}
int sub_0000000140297A00(unsigned char nVersion, int nId, int nDepth);   // 0x0000000140297A00
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
struct D2VileMotherArgsStrc
{
    char unk0x00[0x20];
    int nMaxDistance;                       // 0x20
    char unk0x24[0x28 - 0x24];
    int nLastInClass;                       // 0x28
    char unk0x2C[0x34 - 0x2C];
    int nCounter;                           // 0x34
    char unk0x38[0x68 - 0x38];
};
bool sub_0000000140280D90(D2UnitStrc* pUnit);   // 0x0000000140280D90
unsigned int sub_000000014033A600(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014033A600
// iblis: differs the game and the unit under the type names this unit uses
struct MonStatsRecord_1402BBF90
{
    char unk0x00[0x70];
    unsigned int nCalc;                     // 0x70
};
MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char nVersion, int nId);   // 0x00000001402BC010
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char nVersion, short nClassId);   // 0x00000001402BBF90
int sub_00000001402C20E0(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int nCalc);   // 0x00000001402C20E0
int AITHINK_SpawnAround(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2MonStatsTxt* pRecord);   // 0x00000001404A6AD0
inline MonStatsRecord_1402BBF90* MONSTERS_GetSummonRecord(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    if (pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags8 & 2))
        return sub_00000001402BC010(pUnit->nVersion, pUnit->pMonsterData->nBaseClassId);
    return sub_00000001402BBF90(pUnit->nVersion, (short)pUnit->dwClassId);
}
inline bool MONSTERS_CanSummonMore(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nMax)
{
    if (!sub_0000000140280D90(pUnit))
        return false;
    const unsigned int nMinions = sub_000000014033A600(pGame, pUnit);
    MonStatsRecord_1402BBF90* pRecord = MONSTERS_GetSummonRecord(pUnit);
    if (pRecord && pRecord->nCalc != -1)
    {
        const unsigned int nLimit = sub_00000001402C20E0(pGame->nVersion, pUnit, pUnit, pRecord->nCalc);
        nMax = nLimit < 20 ? nLimit : 20;
    }
    return nMinions < nMax;
}
'''
SP=['        bool bSpawn = false;\n        if (STATLIST_GetUnitAlignment(pUnit) == 0)\n        {\n            D2VileMotherArgsStrc tArgs;\n            tArgs.nMaxDistance = 25;\n            tArgs.nLastInClass = nLastInClass;\n            tArgs.nCounter = 0;\n            sub_0000000140414A50(pGame, pUnit, &tArgs, nullptr, 10);\n            bSpawn = tArgs.nCounter < PARAM(1);\n        }\n        else if (sub_0000000140280D90(pUnit))\n        {\n            bSpawn = MONSTERS_CanSummonMore(pGame, pUnit, PARAM(1));\n        }\n        if (bSpawn && AITHINK_SpawnAround(pGame, pUnit, pTarget, pMonStatsTxt))\n        {\n            ++pAiControl->dwAiParam[0];\n            return;\n        }', '        bool bSpawn;\n        if (STATLIST_GetUnitAlignment(pUnit) == 0)\n        {\n            D2VileMotherArgsStrc tArgs;\n            tArgs.nMaxDistance = 25;\n            tArgs.nLastInClass = nLastInClass;\n            tArgs.nCounter = 0;\n            sub_0000000140414A50(pGame, pUnit, &tArgs, nullptr, 10);\n            bSpawn = tArgs.nCounter < PARAM(1);\n        }\n        else\n        {\n            bSpawn = sub_0000000140280D90(pUnit) && MONSTERS_CanSummonMore(pGame, pUnit, PARAM(1));\n        }\n        if (bSpawn && AITHINK_SpawnAround(pGame, pUnit, pTarget, pMonStatsTxt))\n        {\n            ++pAiControl->dwAiParam[0];\n            return;\n        }']
CI=['    D2DataTablesStrc* pDataTables = DATATBLS_GetTables(nVersion);\n    if (nMonsterId >= 0 && (unsigned long long)nMonsterId < pDataTables->nMonStatsTxtRecordCount)\n        return pDataTables->pMonStatsTxt[nMonsterId].size;\n    return 0;', '    D2DataTablesStrc* pDataTables = DATATBLS_GetTables(nVersion);\n    if (nMonsterId < 0 || (unsigned long long)nMonsterId >= pDataTables->nMonStatsTxtRecordCount)\n        return 0;\n    return pDataTables->pMonStatsTxt[nMonsterId].size;', '    int nChain = 0;\n    D2DataTablesStrc* pDataTables = DATATBLS_GetTables(nVersion);\n    if (nMonsterId >= 0 && (unsigned long long)nMonsterId < pDataTables->nMonStatsTxtRecordCount)\n        nChain = pDataTables->pMonStatsTxt[nMonsterId].size;\n    return nChain;']
GM=['''    D2DataTablesStrc* pDataTables = DATATBLS_GetTables(nVersion);
    if (nId >= 0 && (unsigned long long)nId < pDataTables->nMonStatsTxtRecordCount)
        return &pDataTables->pMonStatsTxt[nId];
    return nullptr;''','''    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nMonStatsTxtRecordCount)
            return &pDataTables->pMonStatsTxt[nId];
    }
    return nullptr;''']
if W and W[0]=='1404A6D10':
    Q['unit']=Q['unit'].replace('    unsigned short nTypeFlags;              // 0x1A\n    char unk0x1C[0x38 - 0x1C];','    unsigned char nTypeFlags8;              // 0x1A\n    char unk0x1B[0x2A - 0x1B];\n    short nBaseClassId;                     // 0x2A\n    char unk0x2C[0x38 - 0x2C];')
    F('1404A6D10','AITHINK_Fn068_VileMother: bears young at a chance while it may have more; claws in combat, and otherwise closes in or circles.',['CTAMNK','CTANMK','CTAMKN','CTAKMN','CTANKM'],'''
    const int nLastInClass = sub_0000000140297A00(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, 301), DATATBLS_GetMonsterChainInfo(pGame->nVersion, pUnit->dwClassId));
    if (pAiControl->dwAiParam[0] < PARAM(0) && CH(2))
    {
@SP@
    }
    if (bCombat)
    {
        if (CH(3))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(6));
        return;
    }
    if (pAiControl->dwAiParam[0] >= PARAM(0) || CH(4))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (CH(5))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    IDLE(15);
''',extra=VM,axes=dict(SP=SP,CI=CI,DF=['inline','__forceinline'],VN=['nRecords <= nMonsterId ? -1 : nMonsterId','nMonsterId >= nRecords ? -1 : nMonsterId']),needs='findcb attack walkf',limit=1000)
