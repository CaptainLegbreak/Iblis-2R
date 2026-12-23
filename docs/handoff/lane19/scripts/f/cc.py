import os
exec(open('/home/claude/s/f/cb.py').read())
import sys; sys.path.insert(0,'/home/claude/s'); import aip
COM=COM.replace('inline int AITHINK_GetSq','__forceinline int AITHINK_GetSq').replace('inline int UNITS_Get','__forceinline int UNITS_Get')
VB2=['    const int nId = MONSTERS_GetBaseId(pUnit);\n    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        return -1;\n    return nId;','    const int nId = MONSTERS_GetBaseId(pUnit);\n    return nId >= 0 && nId < DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount ? nId : -1;']
BB1='    int nId = pUnit->dwClassId;\n    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);\n    if (pRecord)\n        nId = pRecord->nBaseId;\n    return nId;'
if VA=='1404A6140':
    HEAD=HEAD.replace('struct D2MonsterDataStrc','''struct D2AiControlStrc
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc''',1).replace('''    unsigned char nTypeFlag;                // 0x1A
''','''    unsigned char nTypeFlag;                // 0x1A
    char unk0x1B[0x38 - 0x1B];
    D2AiControlStrc* pAiControl;            // 0x38
''').replace('''    char unk0x24[0x30 - 0x24];
''','''    char unk0x24[0x28 - 0x24];
    int nSearchMode;                        // 0x28
    char unk0x2C[0x30 - 0x2C];
''')
    HEAD+=TAB.replace('struct Record_14006CAE0',MSK+'D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0\nstruct Record_14006CAE0',1)
    BODY=COM+DT+BASE+'''inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
@GC@
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
@OW@
}
inline int MONSTERS_HasTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag);
}
// Search callback: keeps the nearest corpse and the nearest living one of two kinds of monster in reach, and counts the living.
// @VA@
'''+SIG+'''
{
    @S@
        return 0;
    if (!pTarget || pTarget->dwUnitType != 1 || !(pTarget->dwFlags & 2) || sub_000000014029D720(pTarget, DATATBLS_GetDataTables(pTarget->nVersion)->pAiTable))
        return 0;
    if (!pArgs->nSearchMode && AIGENERAL_GetMinionOwner(pTarget) != pUnit)
        return 0;
    if (pTarget->dwUnitType != 1)
        return 0;
    @ID@
    if (STATLIST_GetUnitAlignment(pTarget))
        return 0;
    if (pArgs->nSearchMode < 3 && MONSTERS_HasTypeFlag(pTarget, 0xC))
        return 0;
    const int nDistance = AITHINK_GetSquaredDistance(pUnit, pTarget);
    if (nDistance > pArgs->nMaxDistance)
        return 0;
@LS@
    return 0;
}
'''
    AX=dict(S=[S0,S1],SD=SD,VB=VB2,BB=[BB1],BP=['D2UnitStrc* pUnit'],GC=GC2 if 0 else ['    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)\n        return nullptr;\n    return pUnit->pMonsterData->pAiControl;','    if (pUnit->dwUnitType != 1)\n        return nullptr;\n    if (pUnit->pMonsterData)\n        return pUnit->pMonsterData->pAiControl;\n    return nullptr;'],
     OW=['    if (!pAiControl || !pAiControl->pGame)\n        return nullptr;\n    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);','    if (pAiControl && pAiControl->pGame)\n        return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);\n    return nullptr;'],
     ID=['const int nBaseId = MONSTERS_GetBaseId(pTarget);\n    if (nBaseId < 0 || nBaseId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount || ((short)nBaseId != 141 && ((short)nBaseId != 396 || pArgs->nSearchMode == 1)))\n        return 0;','const int nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if ((short)nBaseId != 141 && ((short)nBaseId != 396 || pArgs->nSearchMode == 1))\n        return 0;','const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if (nBaseId != 141 && (nBaseId != 396 || pArgs->nSearchMode == 1))\n        return 0;'],
     LS=['''    if (pTarget->mode == 12)
    {
        if (nDistance < pArgs->nDistance)
        {
            pArgs->pResult = pTarget;
            pArgs->nDistance = nDistance;
        }
    }
    else
    {
        ++pArgs->nCount;
        if (nDistance < pArgs->nSecondDistance)
        {
            pArgs->pSecond = pTarget;
            pArgs->nSecondDistance = nDistance;
        }
    }''','''    if (pTarget->mode != 12)
    {
        ++pArgs->nCount;
        if (nDistance < pArgs->nSecondDistance)
        {
            pArgs->pSecond = pTarget;
            pArgs->nSecondDistance = nDistance;
        }
    }
    else if (nDistance < pArgs->nDistance)
    {
        pArgs->pResult = pTarget;
        pArgs->nDistance = nDistance;
    }'''])
    KEEP=lambda c:c['VB']==0 or c['ID']>0
if VA=='1404ADB40':
    HEAD=HEAD.replace('''    char unk0x24[0x30 - 0x24];
''','''    char unk0x24[0x28 - 0x24];
    int nMaxSecondDistance;                 // 0x28
    char unk0x2C[0x30 - 0x2C];
''').replace('    char unk0x40[0x88 - 0x40];\n    struct StatList* stats; ','    char unk0x40[0x88 - 0x40];\n    struct D2StatListStrc* stats; ')
    HEAD+=aip.Q['states']+TAB.replace('    char unk0x000[0x310];','    char unk0x000[0x2D0];\n    int nStates;                            // 0x2D0\n    char unk0x2D4[0x310 - 0x2D4];')+'int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x0000000140379B10\n'
    HEAD=HEAD.replace('struct StatList* stats;','struct D2StatListStrc* stats;')
    BODY=COM+DT+BASE+aip.H_STATE+'''inline int UNITS_IsDeadMonster(D2UnitStrc* pUnit)
{
@DM@
}
inline int MONSTERS_HasTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag);
}
// Search callback: counts the living ones of its kind without state 141, and keeps the first weak one and the first plain one in reach.
// @VA@
'''+SIG+'''
{
    @S@
        return 0;
    if (!pTarget || pTarget->dwUnitType != 1)
        return 0;
    @ID@
        return 0;
    if (UNITS_IsDeadMonster(pTarget) || sub_0000000140379B10(pGame, pUnit, pTarget, true) || STATES_CheckState(pTarget, 141))
        return 0;
    ++pArgs->nCount;
    if (!pArgs->pResult && AITHINK_GetSquaredDistance(pUnit, pTarget) <= pArgs->nMaxDistance && sub_0000000140281450(pTarget) < pArgs->nLifePercent)
        pArgs->pResult = pTarget;
    if (!pArgs->pSecond && AITHINK_GetSquaredDistance(pUnit, pTarget) <= pArgs->nMaxSecondDistance && !MONSTERS_HasTypeFlag(pTarget, 8))
        pArgs->pSecond = pTarget;
    return 0;
}
'''
    AX=dict(S=[S0,S1],SD=SD,VB=VB2,BB=[BB1],BP=['D2UnitStrc* pUnit'],DM=['    return pUnit->dwUnitType == 1 && (pUnit->mode == 0 || pUnit->mode == 12);'],ID=['const int nBaseId = MONSTERS_GetBaseId(pTarget);\n    if (nBaseId < 0 || nBaseId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount || (short)nBaseId != 453)','if ((short)MONSTERS_GetValidBaseId(pGame, pTarget) != 453)','const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if (nBaseId != 453)'])
    KEEP=lambda c:c['VB']==0 or c['ID']>0
BBS=[BB1,'    const int nId = pUnit->dwClassId;\n    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);\n    return pRecord ? pRecord->nBaseId : nId;','    int nId = pUnit->dwClassId;\n    if (Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId))\n        nId = pRecord->nBaseId;\n    return nId;','    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, pUnit->dwClassId);\n    if (pRecord)\n        return pRecord->nBaseId;\n    return pUnit->dwClassId;','    const unsigned int nId = pUnit->dwClassId;\n    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);\n    if (pRecord)\n        return pRecord->nBaseId;\n    return nId;']
VB3=VB2+['    int nId = MONSTERS_GetBaseId(pUnit);\n    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        nId = -1;\n    return nId;','    const int nId = MONSTERS_GetBaseId(pUnit);\n    if (nId >= 0 && nId < DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)\n        return nId;\n    return -1;']
if VA in('1404ADB40','1404A6140'):
    BODY=BODY.replace('inline int MONSTERS_GetValidBaseId','@VT@ MONSTERS_GetValidBaseId'); AX['VT']=['inline int','inline short','inline unsigned int']; AX['VB']=VB3; AX['BB']=BBS; AX['S']=[S0]
if VA=='1404ADB40':
    AX['ID']=AX['ID']+['switch ((short)MONSTERS_GetValidBaseId(pGame, pTarget))\n    {\n    case 453:\n        break;\n    default:\n        return 0;\n    }\n    if (0)'.replace('\n    if (0)',''),'if (!MONSTERS_IsKind(pGame, pTarget))']
    BODY=BODY.replace('        return 0;\n    if (UNITS_IsDead','@IE@    if (UNITS_IsDead').replace('inline int UNITS_IsDeadM','''inline int MONSTERS_IsKind(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nId = MONSTERS_GetBaseId(pUnit);
    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)
        return 0;
    return (short)nId == 453;
}
inline int UNITS_IsDeadM''')
    AX['IE']=['        return 0;\n','']
    KEEP=lambda c:(c['ID']==3)==(c['IE']==1) and (c['VB']==0 and c['VT']==0 or c['ID'] in (1,2,3))
if VA=='1404A6140':
    AX['OW']=AX['OW'][:1]; AX['LS']=AX['LS'][1:]
    KEEP=lambda c:(c['VB']==0 and c['VT']==0) or c['ID']>0
if VA=='1404A6140':
    AX['BB']=BBS[:1]; AX['VB']=VB2[:1]; AX['GC']=AX['GC'][:1]
    AX['SD']=[SD[0],'    return sub_0000000140413030(pUnit, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget));','    int nX = 0;\n    int nY = 0;\n    nY = UNITS_GetYPosition(pTarget);\n    nX = UNITS_GetXPosition(pTarget);\n    return sub_0000000140413030(pUnit, nX, nY);']
    AX['OW']+=['    if (!pAiControl || !pAiControl->pGame)\n        return 0;\n    D2UnitStrc* pOwner = sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);\n    return pOwner;','    D2UnitStrc* pOwner = nullptr;\n    if (pAiControl && pAiControl->pGame)\n        pOwner = sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);\n    return pOwner;']
    AX['MF']=['nFlag','nFlag) != 0',]
    AX['XY']=['','2']
    for a,b in (('X','nXPos'),('Y','nYPos')):
        BODY=BODY.replace('inline int AITHINK_GetSq','''inline int UNITS_Get%sPosition2(D2UnitStrc* pUnit)
{
    int nPos = 0;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nPos = ((D2StaticPathStrc*)pUnit->pPath)->%s;
        break;
    default:
        if (pUnit->pPath)
            nPos = pUnit->pPath->%s;
        break;
    }
    return nPos;
}
inline int AITHINK_GetSq'''%(a,b,b),1) if 'Get%sPosition2'%a not in BODY else BODY
    BODY=BODY.replace('__forceinline inline','inline')
    AX['SD']=[x.replace('Position(','Position%s('%v) for x in AX['SD'] for v in ('','2')]; del AX['MF'],AX['XY']
    AX['EX']=['    return 0;','    return 0;']
    AX['TY']=['    if (pTarget->dwUnitType != 1)\n        return 0;\n','']
    BODY=BODY.replace(AX['TY'][0]+'    @ID@','@TY@    @ID@')
    AX['MO']=['!pArgs->nSearchMode && AIGENERAL_GetMinionOwner(pTarget) != pUnit','pArgs->nSearchMode == 0 && pUnit != AIGENERAL_GetMinionOwner(pTarget)']
    BODY=BODY.replace(AX['MO'][0],'@MO@'); del AX['EX']
    KEEP=lambda c:(c['VB']==0 and c['VT']==0) or c['ID']>0
if VA=='1404A6140':
    AX['SD']=[AX['SD'][0]]; AX['OW']=AX['OW'][:2]; AX['TY']=AX['TY'][:1]; AX['MO']=AX['MO'][:1]; AX['VT']=AX['VT'][:2]
    sw='\n    {\n    case 141:\n        break;\n    case 396:\n        if (pArgs->nSearchMode == 1)\n            return 0;\n        break;\n    default:\n        return 0;\n    }'
    AX['ID']+=['switch ((short)MONSTERS_GetValidBaseId(pGame, pTarget))'+sw,'const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    if (nBaseId != 141)\n    {\n        if (nBaseId != 396)\n            return 0;\n        if (pArgs->nSearchMode == 1)\n            return 0;\n    }','const bool bKind = MONSTERS_IsKind(pGame, pTarget, pArgs->nSearchMode);\n    if (!bKind)\n        return 0;']
    BODY=BODY.replace('inline D2AiControlStrc* MONSTERS_GetAi','''inline bool MONSTERS_IsKind(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode)
{
    const int nId = MONSTERS_GetValidBaseId(pGame, pUnit);
    if ((short)nId == 141)
        return true;
    if ((short)nId == 396)
        return nMode != 1;
    return false;
}
inline D2AiControlStrc* MONSTERS_GetAi''',1)
    AX['PA']=['pTarget','pResult']
    BODY=BODY.replace('    const int nDistance = AITH','    @PX@const int nDistance = AITH')
    AX['PX']=['','D2UnitStrc* const& pFound = pTarget;\n    ']; del AX['PA']
    L1=AX['LS'][0]; AX['LS']=[L1,L1.replace('= pTarget;','= pFound;')]
    KEEP=lambda c:((c['VB']==0 and c['VT']==0) or c['ID']>0) and c['PX']==c['LS']
