# search callbacks of the monster AI: spec for gy.py, picked by VA_
import os
VA=os.environ['VA_']
HEAD='''#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x38 - 0x18];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct StatList* stats;                 // 0x88
    char unk0x90[0x124 - 0x90];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x30 - 0x24];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
};
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
int sub_0000000140256520(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140256520
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
'''
TAB='''struct D2DataTablesStrc
{
    char unk0x000[0x310];
    const unsigned int* pStateMask_310;     // 0x310
    const unsigned int* pStateMask_318;     // 0x318
    char unk0x320[0x410 - 0x320];
    const unsigned int* pAiTable;     // 0x410
    char unk0x418[0xF98 - 0x418];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
'''
MSK='''int sub_000000014029D720(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x000000014029D720
// iblis: differs the caller tests eax, so the result is an int, and the second argument is a mask of states
'''
TAB2='''struct Record_14006CAE0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct Linked_14006CB50
{
    char unk0x00[5];
    unsigned char nFlags;                   // 0x05
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
'''
if VA in ('1404A7920','1404977F0','140499D00'): TAB+=MSK
TAB+=TAB2
COM='''inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
inline int AITHINK_GetSquaredDistance(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
@SD@
}
'''
SD=['    const int nY = UNITS_GetYPosition(pTarget);\n    const int nX = UNITS_GetXPosition(pTarget);\n    return sub_0000000140413030(pUnit, nX, nY);']
DT='''__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
'''
BASE='''inline int MONSTERS_GetBaseId(@BP@)
{
@BB@
}
inline int MONSTERS_GetValidBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
@VB@
}
'''
VB=['    const int nId = MONSTERS_GetBaseId(@BA@);\n    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        return -1;\n    return nId;',
'    const int nId = MONSTERS_GetBaseId(@BA@);\n    return nId >= 0 && nId < DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount ? nId : -1;','    int nId = MONSTERS_GetBaseId(@BA@);\n    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        nId = -1;\n    return nId;','    const int nId = MONSTERS_GetBaseId(@BA@);\n    if (nId >= 0 && nId < DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        return nId;\n    return -1;']
SIG='int Do(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs)'
AX={}; LIMIT=2000; BODY=''
S0='if (pUnit == pTarget)'; S1='if (pTarget == pUnit)'
DEAD=['pTarget->mode == 0 || pTarget->mode == 12','!pTarget->mode || pTarget->mode == 12']
if VA=='1404A7920':
    HEAD+=TAB
    BODY=COM+DT+'''inline int MONSTERS_IsSoft(@SP@)
{
@SB@
}
'''+'''
// Search callback of FN071 Regurgitator: keeps the nearest soft corpse in reach.
// @VA@
'''.replace('FN071 ','the ')+SIG+'''
{
    @S@
        return 0;
    if (!pTarget || pTarget->dwUnitType != 1 || (pTarget->dwFlags & 0x200) || !(pTarget->dwFlags & 2))
        return 0;
    if (!(@DD@) || sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pAiTable) || STATLIST_GetUnitAlignment(pTarget))
        return 0;
    if (!MONSTERS_IsSoft(@SV@))
        return 0;
    const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);
    if (nDistance > pArgs->nDistance)
        return 0;
    pArgs->pResult = pTarget;
    pArgs->nDistance = nDistance;
    return 0;
}
'''
    AX=dict(S=[S0,S1],DD=DEAD,SD=SD,SP=['unsigned char nVersion, int nMonsterId','D2GameStrc* pGame, D2UnitStrc* pUnit'],SV=['pGame->nVersion, pTarget->dwClassId','pGame, pTarget'],SB=['    Linked_14006CB50* pRecord = sub_000000014006CB50(@SC@);\n    if (!pRecord)\n        return 0;\n    return pRecord->nFlags & 0x10;','    Linked_14006CB50* pRecord = sub_000000014006CB50(@SC@);\n    return pRecord ? pRecord->nFlags & 0x10 : 0;'],SC=['nVersion, nMonsterId','pGame->nVersion, pUnit->dwClassId'])
    KEEP=lambda c:c['SP']==c['SV']==c['SC']
if VA=='1404A8760':
    HEAD+=TAB
    BODY=COM+DT+BASE+'''
// Search callback of the Oblivion Knight: keeps the nearest Doom Knight of its side, and the nearest wounded one.
// @VA@
'''+SIG+'''
{
    @S@
        return 0;
    if (!pTarget || pTarget->dwUnitType != 1 || @DD@ || !(pTarget->dwFlags & 2))
        return 0;
    @ID@
        return 0;
    const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);
    if (nDistance > pArgs->nMaxDistance || !sub_0000000140256520(pUnit, pTarget) || STATLIST_GetUnitAlignment(pTarget))
        return 0;
    if (nDistance < pArgs->nDistance)
    {
        pArgs->pResult = pTarget;
        pArgs->nDistance = nDistance;
    }
    if (nDistance < pArgs->nSecondDistance && sub_0000000140281450(pTarget) < 40)
    {
        pArgs->pSecond = pTarget;
        pArgs->nSecondDistance = nDistance;
    }
    return 0;
}
'''
    AX=dict(S=[S0,S1],DD=DEAD,SD=SD,VB=VB,ID=['const int nBaseId = MONSTERS_GetBaseId(@BA2@);\n    if (nBaseId < 0 || nBaseId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount || ((short)nBaseId != 310))','if ((unsigned short)MONSTERS_GetValidBaseId(pGame, pTarget) != 310)','if (MONSTERS_GetValidBaseId(pGame, pTarget) != 310)','const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if (nBaseId != 310)'])
if VA=='1404A1820':
    HEAD+=TAB
    BODY=COM+DT+BASE+'''inline int UNITS_IsDeadMonster(D2UnitStrc* pTarget)
{
    return pTarget->dwUnitType == 1 && (@DD@);
}
inline int UNITS_IsMonster(D2UnitStrc* pTarget)
{
    return pTarget->dwUnitType == 1;
}
// Search callback of the Zealot: counts the wounded Zealots and Cantors of its side in reach and keeps the weakest.
// @VA@
'''+SIG+'''
{
    @S@
        return 0;
    if (!pTarget || @MT@ || !sub_0000000140256520(pUnit, pTarget) || STATLIST_GetUnitAlignment(pTarget) == 2)
        return 0;
    @AL@
    @ID@
    @T1@
        return 0;
    const int nLife = sub_0000000140281450(pTarget);
    if (nLife > 60)
        return 0;
    ++pArgs->nCount;
@LK@
    return 0;
}
'''
    AX=dict(S=[S0,S1],DD=DEAD,SD=SD,VB=VB,ID=['const int nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if ((short)nBaseId != 235 && (short)nBaseId != 238)\n        return 0;','const int nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    switch ((short)nBaseId)\n    {\n    case 235:\n    case 238:\n        break;\n    default:\n        return 0;\n    }','const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if (nBaseId != 235 && nBaseId != 238)\n        return 0;','switch ((short)MONSTERS_GetValidBaseId(pGame, pTarget))\n    {\n    case 235:\n    case 238:\n        break;\n    default:\n        return 0;\n    }'],LL=['pArgs->nLife <= 0 || nLife < pArgs->nLife','!(pArgs->nLife > 0 && nLife >= pArgs->nLife)'],LK=['    if (@LL@)\n    {\n        pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;\n    }','    if (pArgs->nLife <= 0)\n    {\n        pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;\n    }\n    else if (nLife < pArgs->nLife)\n    {\n        pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;\n    }','    if (pArgs->nLife > 0 && nLife >= pArgs->nLife)\n        return 0;\n    pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;','    if (pArgs->nLife > 0)\n    {\n        if (nLife < pArgs->nLife)\n        {\n        pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;\n        }\n        return 0;\n    }\n    pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;','    const int nLowest = pArgs->nLife;\n    if (nLowest <= 0 || nLife < nLowest)\n    {\n        pArgs->pResult = pTarget;\n        pArgs->nLife = nLife;\n    }'],T1=['if (AITHINK_GetSquaredDistance(pUnit, pTarget) > pArgs->nMaxDistance)','const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);\n    if (nDistance > pArgs->nMaxDistance)'],AL=['if (pTarget->dwUnitType == 1 && (@DD@))\n        return 0;','if (UNITS_IsDeadMonster(pTarget))\n        return 0;'],MT=['pTarget->dwUnitType != 1','!UNITS_IsMonster(pTarget)'])
if VA=='1404977F0':
    HEAD+=TAB
    BODY=COM+DT+BASE+'''
// Search callback of the Fallen Shaman: keeps the last corpse of a Fallen in reach that can be raised again.
// @VA@
'''+SIG+'''
{
    @S@
        return 0;
    if (!pTarget || pTarget->dwUnitType != 1)
        return 0;
    @ID@
    if (STATLIST_GetUnitAlignment(pTarget) || !(pTarget->dwFlags & 2))
        return 0;
    if (sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pAiTable) || pTarget->mode != 12)
        return 0;
    if (sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pStateMask_318) || sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pStateMask_310))
        return 0;
    const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);
    if (nDistance > pArgs->nMaxDistance)
        return 0;
    if (pTarget->dwUnitType == 1 && pTarget->pMonsterData && (pTarget->pMonsterData->nTypeFlag & 0xC))
        return 0;
    ++pArgs->nCount;
    pArgs->pResult = pTarget;
    pArgs->nDistance = nDistance;
    return 0;
}
'''
    AX=dict(S=[S0,S1],SD=SD,VB=VB,ID=['const int nBaseId = MONSTERS_GetBaseId(@BA2@);\n    if (nBaseId < 0 || nBaseId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount || ((short)nBaseId != 19 && (short)nBaseId != 58))\n        return 0;','const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if (nBaseId != 19 && nBaseId != 58)\n        return 0;','const int nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if ((short)nBaseId != 19 && (short)nBaseId != 58)\n        return 0;'])

if 'MONSTERS_GetBaseId' in BODY:
    AX.update(BP=['D2UnitStrc* pUnit','unsigned char nVersion, int nId'],BB=["""    int nId = pUnit->dwClassId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;""","""    Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nId);
    if (pRecord)
        return pRecord->nBaseId;
    return nId;""","""    Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;""","""    const int nId = pUnit->dwClassId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);
    return pRecord ? pRecord->nBaseId : nId;""","""    Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nId);
    return pRecord ? pRecord->nBaseId : nId;"""],BA=['pUnit','pUnit->nVersion, pUnit->dwClassId'],BA2=['pTarget','pTarget->nVersion, pTarget->dwClassId'])
    KEEP=lambda c:c['BP']==c['BA']==c['BA2']==[0,1,1,0,1][c['BB']]
LIFE='''struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
'''
GETLIFE='''__forceinline int UNITS_GetLife(D2UnitStrc* pUnit)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, 6);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, 6 << 16, pRecord);
}
'''
if VA=='140499D00':
    HEAD=HEAD.replace('''    char unk0x24[0x30 - 0x24];
    int nLifePercent;                       // 0x30
''','''    char unk0x24[0x28 - 0x24];
    bool bAnyUndead;                        // 0x28
    char unk0x29[0x30 - 0x29];
    bool bBosses;                           // 0x30
    char unk0x31[0x34 - 0x31];
''')
    HEAD+=TAB.replace('''    short nBaseId;                          // 0x32
''','''    short nBaseId;                          // 0x32
    char unk0x34[0x3D - 0x34];
    unsigned char nFlags3D;                 // 0x3D
''')+LIFE
    BODY=COM+DT+GETLIFE+'''inline int MONSTERS_IsUndead(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return 0;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, pUnit->dwClassId);
    if (!pRecord)
        return 0;
@UD@
}
inline int UNITS_CheckStateMask(D2UnitStrc* pUnit, const unsigned int* pMask)
{
    return sub_000000014029D720(pUnit, pMask);
}
// Search callback of the Greater Mummy: counts the undead of its side in reach, and keeps the last one to raise and the last one to heal.
// @VA@
'''+SIG+'''
{
    if (!pTarget || pTarget->dwUnitType != 1 || @S@ || !sub_0000000140256520(pUnit, pTarget) || STATLIST_GetUnitAlignment(pTarget) == 2 || !(pTarget->dwFlags & 2)
        || sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pAiTable))
        return 0;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pGame->nVersion, pTarget->dwClassId);
    if (pArgs->bAnyUndead)
    {
        if (!MONSTERS_IsUndead(pTarget))
            return 0;
    }
    else if (!(pRecord->nFlags3D & 8))
    {
        return 0;
    }
    if (!pArgs->bBosses && pTarget->dwUnitType == 1 && pTarget->pMonsterData && (pTarget->pMonsterData->nTypeFlag & 8))
        return 0;
    if (AITHINK_GetSquaredDistance(pUnit, pTarget) > pArgs->nMaxDistance)
        return 0;
    ++pArgs->nLife;
    if (pTarget->mode == 12 && !sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pStateMask_318) && !sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pStateMask_310))
    {
        ++pArgs->nCount;
        pArgs->pResult = pTarget;
        return 0;
    }
    const int nLife = UNITS_GetLife(pTarget);
    if (STATLIST_GetMaxLifeFromUnit(pTarget) != nLife && pTarget->mode != 0)
    {
        ++pArgs->nCount;
        pArgs->pSecond = pTarget;
    }
    return 0;
}
'''
    AX=dict(S=[S0[4:-1],S1[4:-1]],SD=SD,UD=['    return (pRecord->nFlags3D & 8) || (pRecord->nFlags3D & 0x10);','    const unsigned char nFlags = pRecord->nFlags3D;\n    if (nFlags & 8)\n        return 1;\n    return (nFlags & 0x10) != 0;','    if (pRecord->nFlags3D & 8)\n        return 1;\n    if (pRecord->nFlags3D & 0x10)\n        return 1;\n    return 0;'])
if VA=='14049AA80':
    HEAD+=LIFE
    BODY=COM+GETLIFE+'''inline @BT@ UNITS_IsMonster(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 1;
}
inline @BT@ UNITS_IsPlayer(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0;
}
inline @BT@ UNITS_IsDead(D2UnitStrc* pUnit)
{
@DF@
}
inline @BT@ UNITS_IsPlayerOrMonster(D2UnitStrc* pUnit)
{
@PM@
}
// Search callback: keeps the nearest living player or monster whose life is at or below the given percentage.
// @VA@
'''+SIG+'''
{
    if (!UNITS_IsPlayerOrMonster(pTarget) || @S@)
        return 0;
    @DK@
        return 0;
    const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);
    if (nDistance > pArgs->nDistance)
        return 0;
    @LF@
        return 0;
    pArgs->pResult = pTarget;
    pArgs->nDistance = nDistance;
    return 0;
}
'''
    AX=dict(S=[S0[4:-1],S1[4:-1]],DD=DEAD,SD=SD,BT=['int','bool'],DF=['    return UNITS_IsMonster(pUnit) && (pUnit->mode == 0 || pUnit->mode == 12);','    if (pUnit->dwUnitType == 1)\n    {\n        if (pUnit->mode == 0)\n            return 1;\n        if (pUnit->mode == 12)\n            return 1;\n    }\n    return 0;','    switch (pUnit->dwUnitType)\n    {\n    case 1:\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    default:\n        return 0;\n    }','    if (!UNITS_IsMonster(pUnit))\n        return 0;\n    return pUnit->mode == 0 || pUnit->mode == 12;'],DK=['if (pTarget->dwUnitType == 1 && (@DD@))','if (UNITS_IsDead(pTarget))'],PM=['    return UNITS_IsMonster(pUnit) || UNITS_IsPlayer(pUnit);','    if (!UNITS_IsMonster(pUnit) && !UNITS_IsPlayer(pUnit))\n        return 0;\n    return 1;','    return pUnit && (pUnit->dwUnitType == 1 || pUnit->dwUnitType == 0);','    if (!pUnit)\n        return 0;\n    return pUnit->dwUnitType == 1 || pUnit->dwUnitType == 0;','    if (pUnit)\n    {\n        if (pUnit->dwUnitType == 1)\n            return 1;\n        if (pUnit->dwUnitType == 0)\n            return 1;\n    }\n    return 0;'],LF=['const int nLife = UNITS_GetLife(pTarget);\n    if (nLife > STATLIST_GetMaxLifeFromUnit(pTarget) / 100 * pArgs->nLifePercent)','if (UNITS_GetLife(pTarget) > STATLIST_GetMaxLifeFromUnit(pTarget) / 100 * pArgs->nLifePercent)'])
CTL='''struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
'''
if VA in ('1404AC2E0','1404AC4B0'):
    HEAD=HEAD.replace('struct D2MonsterDataStrc',CTL+'struct D2MonsterDataStrc').replace('''    unsigned char nTypeFlag;                // 0x1A
''','''    unsigned char nTypeFlag;                // 0x1A
    char unk0x1B[0x38 - 0x1B];
    D2AiControlStrc* pAiControl;            // 0x38
''')
    CTG='''inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
@GC@
}
'''
    GC=['    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)\n        return nullptr;\n    return pUnit->pMonsterData->pAiControl;','    return pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;','    if (!pUnit || pUnit->dwUnitType != 1)\n        return nullptr;\n    if (pUnit->pMonsterData)\n        return pUnit->pMonsterData->pAiControl;\n    return nullptr;','    if (!pUnit || pUnit->dwUnitType != 1)\n        return nullptr;\n    D2MonsterDataStrc* const& pMonsterData = pUnit->pMonsterData;\n    if (pMonsterData)\n        return pMonsterData->pAiControl;\n    return nullptr;','    if (pUnit->dwUnitType == 1)\n    {\n        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;\n        if (pMonsterData)\n            return pMonsterData->pAiControl;\n    }\n    return nullptr;']
if VA=='1404AC2E0':
    HEAD=HEAD.replace('''    char unk0x90[0x124 - 0x90];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];''','''    char unk0x90[0xE8 - 0x90];
    int dwOwnerType;                        // 0xE8
    int dwOwnerGUID;                        // 0xEC
    char unk0xF0[0x124 - 0xF0];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];''')
    HEAD+=TAB+'D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0\n'
    BODY=COM+DT+CTG+BASE.split('inline int MONSTERS_GetValidBaseId')[0]+'''@IK@ @VR@ MONSTERS_ValidateMonsterId(unsigned char nVersion, @VT@ nMonsterId)
{
@VM@
}
inline int MONSTERS_GetId(D2GameStrc* pGame, int nMonsterId)
{
    return MONSTERS_ValidateMonsterId(pGame->nVersion, nMonsterId);
}
inline int MONSTERS_IsBaseId(unsigned char nVersion, D2UnitStrc* pUnit, int nMonsterId)
{
    return MONSTERS_GetBaseId(pUnit) == MONSTERS_ValidateMonsterId(nVersion, nMonsterId);
}
inline D2UnitStrc* UNITS_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
@HO@
}
// Search callback: the first living one of its kind in reach that has no mark yet, for a searcher without an owner.
// @VA@
'''+SIG.replace('int Do','D2UnitStrc* Do')+'''
{
    @S@
        return nullptr;
    if (!pTarget || pTarget->dwUnitType != 1 || @DD@)
        return nullptr;
    @ID@
        return nullptr;
    if (!sub_0000000140256520(pUnit, pTarget) || STATLIST_GetUnitAlignment(pTarget))
        return nullptr;
    if (UNITS_GetOwner(pGame, pUnit) || MONSTERS_GetAiControl(pTarget)->dwAiParam[0] != -1)
        return nullptr;
    if (AITHINK_GetSquaredDistance(pUnit, pTarget) > pArgs->nMaxDistance)
        return nullptr;
    return pTarget;
}
'''
    AX=dict(S=[S0,S1],DD=DEAD,SD=SD,GC=GC,HO=['    if (!pUnit || !(pUnit->secondaryFlags & 0x400))\n        return nullptr;\n    return sub_00000001403772D0(pGame, pUnit->dwOwnerType, pUnit->dwOwnerGUID);'],VT=['int','short','const int&','unsigned short','const int','const short&'],VR=['int','short'],IK=['inline','__forceinline'],VM=['    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);\n    int nResult = nMonsterId;\n    if (pTables->nMonStatsTxtRecordCount <= nMonsterId)\n        nResult = -1;\n    return nResult;','    return DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount <= nMonsterId ? -1 : nMonsterId;','    return DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount > nMonsterId ? nMonsterId : -1;','    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;\n    return nMonsterId >= nRecords ? -1 : nMonsterId;','    return nMonsterId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount ? -1 : nMonsterId;','    if (nMonsterId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)\n        return -1;\n    return nMonsterId;','    if (nMonsterId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)\n        nMonsterId = -1;\n    return nMonsterId;','    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);\n    return nMonsterId < pTables->nMonStatsTxtRecordCount ? nMonsterId : -1;'],ID=['if (MONSTERS_GetBaseId(pTarget) != MONSTERS_ValidateMonsterId(pGame->nVersion, 492))','const int nBaseId = MONSTERS_GetBaseId(pTarget);\n    const int nWanted = MONSTERS_ValidateMonsterId(pGame->nVersion, 492);\n    if (nBaseId != nWanted)','const int nBaseId = MONSTERS_GetBaseId(pTarget);\n    int nWanted = 492;\n    if (nWanted >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        nWanted = -1;\n    if (nBaseId != nWanted)','if (MONSTERS_GetBaseId(pTarget) != MONSTERS_GetId(pGame, 492))','const int nBaseId = MONSTERS_GetBaseId(pTarget);\n    if (MONSTERS_ValidateMonsterId(pGame->nVersion, 492) != nBaseId)','if (MONSTERS_GetBaseId(pTarget) - MONSTERS_ValidateMonsterId(pGame->nVersion, 492))','if ((short)MONSTERS_GetBaseId(pTarget) != MONSTERS_ValidateMonsterId(pGame->nVersion, 492))','if (!MONSTERS_IsBaseId(pGame->nVersion, pTarget, 492))','if (MONSTERS_ValidateMonsterId(pGame->nVersion, 492) != MONSTERS_GetBaseId(pTarget))','const int nBaseId = MONSTERS_GetBaseId(pTarget);\n    if (nBaseId != MONSTERS_ValidateMonsterId(pGame->nVersion, 492))'],
     BP=['D2UnitStrc* pUnit'],BB=['    int nId = pUnit->dwClassId;\n    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);\n    if (pRecord)\n        nId = pRecord->nBaseId;\n    return nId;'],BA2=['pTarget'])
LOOK='''namespace
{
// The verified unit-list lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140377260
__declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
}
'''
if VA=='1404AC4B0':
    HEAD=HEAD.replace('''    char unk0x90[0x124 - 0x90];''','''    char unk0x90[0xD8 - 0x90];
    D2GameStrc* pUnkD8;                     // 0xD8
    char unk0xE0[0x124 - 0xE0];''').replace('''    char unk0x128[0x1BD - 0x128];''','''    char unk0x128[0x158 - 0x128];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];''').replace('''    unsigned char nVersion;                 // 0x106
''','''    unsigned char nVersion;                 // 0x106
    char unk0x107[0x2230 - 0x107];
    struct D2UnitStrc* pPlayerList[128];    // 0x2230
    struct D2UnitStrc* pMonsterList[128];   // 0x2630
    struct D2UnitStrc* pObjectList[128];    // 0x2A30
    struct D2UnitStrc* pItemList[128];      // 0x2E30
    struct D2UnitStrc* pMissileList[128];   // 0x3230
''')
    HEAD+=LOOK
    BODY=COM+CTG+'''inline D2GameStrc* UNITS_GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}
inline D2UnitStrc* SUNIT_FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}
// Notes a monster as the one to follow when it is no farther off than the one noted before; no monster clears the note.
// @VA@
void Do(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    @X@
}
'''
    AX=dict(GC=GC,SD=SD,X=['''if (!pTarget)
    {
        pAiControl->dwAiParam[0] = -1;
        return;
    }
    D2UnitStrc* pNoted = SUNIT_FindUnit(UNITS_GetGame(pUnit), 1, pAiControl->dwAiParam[0]);
    if (pNoted && AITHINK_GetSquaredDistance(pUnit, pTarget) > AITHINK_GetSquaredDistance(pUnit, pNoted))
        return;
    pAiControl->dwAiParam[0] = pTarget->dwUnitId;''','''if (pTarget)
    {
        D2UnitStrc* pNoted = SUNIT_FindUnit(UNITS_GetGame(pUnit), 1, pAiControl->dwAiParam[0]);
        if (!pNoted || AITHINK_GetSquaredDistance(pUnit, pTarget) <= AITHINK_GetSquaredDistance(pUnit, pNoted))
            pAiControl->dwAiParam[0] = pTarget->dwUnitId;
    }
    else
    {
        pAiControl->dwAiParam[0] = -1;
    }''','''if (!pTarget)
    {
        pAiControl->dwAiParam[0] = -1;
        return;
    }
    const int nNotedId = pAiControl->dwAiParam[0];
    D2UnitStrc* pNoted = SUNIT_FindUnit(UNITS_GetGame(pUnit), 1, nNotedId);
    if (!pNoted || AITHINK_GetSquaredDistance(pUnit, pTarget) <= AITHINK_GetSquaredDistance(pUnit, pNoted))
        pAiControl->dwAiParam[0] = pTarget->dwUnitId;'''])
if VA=='1404AC4B0': BODY=BODY.replace('inline int AITHINK_GetSq','__forceinline int AITHINK_GetSq').replace('inline int UNITS_Get','__forceinline int UNITS_Get')
if VA=='1404AC4B0': AX['X']=[AX['X'][1].replace('        D2UnitStrc* pNoted = SUNIT_FindUnit(UNITS_GetGame(pUnit), 1, pAiControl->dwAiParam[0]);','        const int nNotedId = pAiControl->dwAiParam[0];\n        D2UnitStrc* pNoted = SUNIT_FindUnit(UNITS_GetGame(pUnit), 1, nNotedId);')]
