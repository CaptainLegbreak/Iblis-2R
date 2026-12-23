import os
exec(open('/home/claude/s/f/cb.py').read())
if VA=='1404A9670':
    HEAD='''#include "D2Assert.h"
struct D2LevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2MonsterRegionStrc
{
    char unk0x00[0x2E0];
    int nTrapVariant;                       // 0x2E0
};
struct D2GameStrc
{
    char unk0x00[0x1D0];
    D2MonsterRegionStrc* pMonReg[256];      // 0x1D0
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
'''
    BODY='''inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
@LV@
}
@RR@
// Which arrow a trap of this area shoots: always the first below level 40, otherwise one of three, rolled once for the area.
// @VA@
int Do(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
    @RG@
@X@
}
'''
    ex=['0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed','pUnit->pSeed.nHighSeed + 0x6AC690C5ull * pUnit->pSeed.nLowSeed']
    st=['    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);\n    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;\n','    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;\n    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);\n']
    RR=['inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    unsigned long long nSeed = %s;\n%s    return (unsigned int)nSeed;\n}\n'%(e,s) for e in ex for s in st]+['inline unsigned int SEED_Roll(D2SeedStrc* pSeed)\n{\n    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;\n%s    return (unsigned int)nSeed;\n}\ninline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return SEED_Roll(&pUnit->pSeed);\n}\n'%s.replace('pUnit->pSeed.','pSeed->') for s in st]
    AX=dict(LV=['    if (!pRoom)\n        return 0;\n    return pRoom->data->pLevel->nLevelId;','    return pRoom ? pRoom->data->pLevel->nLevelId : 0;','    if (pRoom)\n        return pRoom->data->pLevel->nLevelId;\n    return 0;'],RR=RR,RG=['D2MonsterRegionStrc* pMonsterRegion = pGame->pMonReg[nLevelId];','D2MonsterRegionStrc*& pMonsterRegion = pGame->pMonReg[nLevelId];'],
      X=['''    int nVariant = pMonsterRegion->nTrapVariant;
    if (nVariant < 0)
    {
        if (nLevelId < 40)
            nVariant = 0;
        else
            nVariant = AI_RollUnitSeed(pUnit) % 3;
        pMonsterRegion->nTrapVariant = nVariant;
    }
    return nVariant;''','''    if (pMonsterRegion->nTrapVariant < 0)
    {
        if (nLevelId < 40)
            pMonsterRegion->nTrapVariant = 0;
        else
            pMonsterRegion->nTrapVariant = AI_RollUnitSeed(pUnit) % 3;
    }
    return pMonsterRegion->nTrapVariant;''','''    if (pMonsterRegion->nTrapVariant < 0)
    {
        if (nLevelId >= 40)
            pMonsterRegion->nTrapVariant = AI_RollUnitSeed(pUnit) % 3;
        else
            pMonsterRegion->nTrapVariant = 0;
    }
    return pMonsterRegion->nTrapVariant;''','''    if (pMonsterRegion->nTrapVariant >= 0)
        return pMonsterRegion->nTrapVariant;
    if (nLevelId < 40)
    {
        pMonsterRegion->nTrapVariant = 0;
        return 0;
    }
    pMonsterRegion->nTrapVariant = AI_RollUnitSeed(pUnit) % 3;
    return pMonsterRegion->nTrapVariant;'''])
if VA=='140489AC0':
    HEAD=HEAD+TAB.replace('0xF98 - 0x418','0xF98 - 0x418').replace('''    int nMonStatsTxtRecordCount;            // 0xF98
''','''    int nMonStatsTxtRecordCount;            // 0xF98
    char unk0xF9C[0x1300 - 0xF9C];
    int nPassives;                          // 0x1300
''')+'''struct Record_1401B7560
{
    char unk0x000[0x110];
    short nNpcClass;                        // 0x110
    signed char nPassive;                   // 0x112
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
struct Owner;
int sub_0000000140363C70(Owner*, int);   // 0x0000000140363C70
'''
    BODY=DT+'''inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
@CI@
}
inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
@UI@
}
// @VA@
int Do(D2GameStrc* pGame, Owner* pOwner, D2UnitStrc* pNpc, int nSkillId)
{
@X@
}
'''
    def ci(f): return ['    return pUnit ? pUnit->%s : -1;'%f,'    if (!pUnit)\n        return -1;\n    return pUnit->%s;'%f,'    if (pUnit)\n        return pUnit->%s;\n    return -1;'%f]
    AX=dict(CI=ci('dwClassId'),UI=ci('dwUnitId'),X=['''    Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, nSkillId);
    if (!pRecord)
        return 0;
    if (!pRecord->nNpcClass)
        return 1;
    if (pRecord->nNpcClass == @US@UNITS_GetClassId(pNpc))
        return 0;
    const int nPassive = pRecord->nPassive;
    if (nPassive < 0 || nPassive >= DATATBLS_GetDataTables(pGame->nVersion)->nPassives || !pOwner)
        return 1;
    if (sub_0000000140363C70(pOwner, UNITS_GetUnitId(pNpc)) != nPassive)
        return 1;
    return 0;''','''    Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, nSkillId);
    if (!pRecord)
        return 0;
    const int nNpcClass = pRecord->nNpcClass;
    if (!pRecord->nNpcClass)
        return 1;
    if (nNpcClass == @US@UNITS_GetClassId(pNpc))
        return 0;
    const int nPassive = pRecord->nPassive;
    if (nPassive >= 0 && nPassive < DATATBLS_GetDataTables(pGame->nVersion)->nPassives && pOwner && sub_0000000140363C70(pOwner, UNITS_GetUnitId(pNpc)) == nPassive)
        return 0;
    return 1;''','''    Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, nSkillId);
    if (pRecord)
    {
        const short nNpcClass = pRecord->nNpcClass;
        if (!nNpcClass)
            return 1;
        if (nNpcClass != @US@UNITS_GetClassId(pNpc))
        {
            const int nPassive = pRecord->nPassive;
            if (nPassive < 0 || nPassive >= DATATBLS_GetDataTables(pGame->nVersion)->nPassives || !pOwner)
                return 1;
            if (sub_0000000140363C70(pOwner, UNITS_GetUnitId(pNpc)) != nPassive)
                return 1;
        }
    }
    return 0;'''],US=['(unsigned short)','(short)',''])
