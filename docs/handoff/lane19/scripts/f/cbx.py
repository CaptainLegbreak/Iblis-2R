exec(open('/home/claude/s/f/cb.py').read())
AX['S']=AX['S'][:1]; AX['DD']=AX['DD'][:1]; AX['LL']=AX['LL'][:1]; AX['MT']=AX['MT'][:1]; AX['T1']=AX['T1'][:1]
C='\n    {\n    case 235:\n    case 238:\n        break;\n    default:\n        return 0;\n    }'
AX['ID']=['switch ((short)MONSTERS_GetValidBaseId(pGame, pTarget))'+C,'switch (MONSTERS_GetValidBaseId(pGame, pTarget))'+C,'const short nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    switch (nBaseId)'+C,'if (!MONSTERS_IsZealot(MONSTERS_GetValidBaseId(pGame, pTarget)))\n        return 0;','if (!MONSTERS_IsZealot(pGame, pTarget))\n        return 0;']
BODY=BODY.replace('inline int MONSTERS_GetValidBaseId','inline @RT@ MONSTERS_GetValidBaseId').replace('inline int UNITS_IsDeadMonster','''inline int MONSTERS_IsZealot(@ZT@ nBaseId)
{
    return nBaseId == 235 || nBaseId == 238;
}
inline int MONSTERS_IsZealot(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    switch ((short)MONSTERS_GetValidBaseId(pGame, pUnit))
    {
    case 235:
    case 238:
        return 1;
    }
    return 0;
}
inline int UNITS_IsDeadMonster''')
AX['RT']=['int','short']; AX['ZT']=['short','int']; AX['BB']=AX['BB'][:4:2]+AX['BB'][4:]
K0=lambda c:c['BP']==c['BA']==c['BA2']==[0,1,1][c['BB']]
KEEP=lambda c:K0(c) and (c['ID']==3 or c['ZT']==0) and (c['ID']!=1 or c['RT']==1)
LIMIT=3000
A='pArgs->pResult = pTarget;'; B='pArgs->nLife = nLife;'
def f(o,i): return '    if (pArgs->nLife > 0)\n    {\n        if (nLife < pArgs->nLife)\n        {\n            %s\n            %s\n        }\n        return 0;\n    }\n    %s\n    %s'%(i+o)
AX['LK']=[f((A,B),(A,B)),f((A,B),(B,A)),f((B,A),(A,B)),f((B,A),(B,A)),
'    if (pArgs->nLife > 0)\n    {\n        if (nLife >= pArgs->nLife)\n            return 0;\n        %s\n        %s\n        return 0;\n    }\n    %s\n    %s'%(A,B,A,B),
'    if (pArgs->nLife <= 0)\n    {\n        %s\n        %s\n        return 0;\n    }\n    if (nLife < pArgs->nLife)\n    {\n        %s\n        %s\n    }'%(A,B,A,B)]
AX['ID']=AX['ID'][1:2]; AX['VB']=AX['VB'][:1]; AX['BB']=AX['BB'][:1]
KEEP=lambda c:K0(c) and c['ZT']==0 and c['RT']==1

R='nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount'
P='nId >= 0 && nId < DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount'
AX['VB']=['    if (pUnit->dwUnitType == 1)\n    {\n        const int nId = MONSTERS_GetBaseId(pUnit);\n        if (%s)\n            return nId;\n    }\n    return -1;'%P,
'    if (pUnit->dwUnitType != 1)\n        return -1;\n    const int nId = MONSTERS_GetBaseId(pUnit);\n    if (%s)\n        return nId;\n    return -1;'%P,
'    const int nId = pUnit->dwUnitType == 1 ? MONSTERS_GetBaseId(pUnit) : -1;\n    if (%s)\n        return -1;\n    return nId;'%R,
'    int nId = -1;\n    if (pUnit->dwUnitType == 1)\n        nId = MONSTERS_GetBaseId(pUnit);\n    if (%s)\n        return -1;\n    return nId;'%R,
'    const int nId = MONSTERS_GetBaseId(pUnit);\n    if (%s)\n        return -1;\n    return nId;'%R,
'    int nId = -1;\n    if (pUnit->dwUnitType == 1)\n    {\n        nId = MONSTERS_GetBaseId(pUnit);\n        if (%s)\n            nId = -1;\n    }\n    return nId;'%R]
AX['RT']=['int','short']
sw='\n    {\n    case 235:\n    case 238:\n        break;\n    default:\n        return 0;\n    }'
AX['AL']=['if (UNITS_IsDeadMonster(pTarget))\n        return 0;','int nBaseId = -1;\n    if (pTarget->dwUnitType == 1)\n    {\n        if (@DD@)\n            return 0;\n        nBaseId = MONSTERS_GetValidBaseId(pGame, pTarget);\n    }','if (pTarget->dwUnitType == 1 && (@DD@))\n        return 0;']
AX['ID']=['switch (MONSTERS_GetValidBaseId(pGame, pTarget))'+sw,'switch ((short)MONSTERS_GetValidBaseId(pGame, pTarget))'+sw,'switch ((short)nBaseId)'+sw]
KEEP=lambda c:K0(c) and c['ZT']==0 and (c['AL']==1)==(c['ID']==2) and (c['ID']!=0 or c['RT']==1)
