import sys; sys.path.insert(0,'/home/claude/s')
_c30=sys.argv; sys.argv=['f29.py','NONE']
exec(open('/home/claude/s/f/f29.py').read())
sys.argv=_c30; W=sys.argv[1:]
VB=['''    const int nRecords = DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount;
    return nRecords <= nMonsterId ? -1 : nMonsterId;''','''    return nMonsterId >= DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount ? -1 : nMonsterId;''','''    if (nMonsterId >= DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nMonsterId;''','''    D2DataTablesStrc* pDataTables = DATATBLS_GetTables(nVersion);
    if (pDataTables->nMonStatsTxtRecordCount <= nMonsterId)
        nMonsterId = -1;
    return nMonsterId;''']
MG=['''    return (D2MonStatsTxt*)sub_000000014006CAE0(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, nMonsterId));''','''    const unsigned char nVersion = pGame->nVersion;
    return (D2MonStatsTxt*)sub_000000014006CAE0(nVersion, SKILLDESC_ValidateMonsterId(nVersion, nMonsterId));''','''    const int nId = SKILLDESC_ValidateMonsterId(pGame->nVersion, nMonsterId);
    return (D2MonStatsTxt*)sub_000000014006CAE0(pGame->nVersion, nId);''']
CR=['''    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;''','''    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;''','''    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    return pMonsterData ? pMonsterData->pAiControl : nullptr;''']
LISTS='''    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    D2UnitStrc* pSpecialList;               // 0x3630
'''
GETU='''static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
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
@GU@ D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList;
    if (nUnitType == 5)
        ppList = &pGame->pSpecialList;
    else
        ppList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppList)
    {
        for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}
'''
OWN='''inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->dwOwnerType, pUnit->dwOwnerGUID);
}
'''
IMP='''int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
struct Record_14006CAE0;
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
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
@DF@ int SKILLDESC_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
@VB@
}
@DF@ D2MonStatsTxt* MONSTERMODE_GetMonStatsTxtRecord(D2GameStrc* pGame, int nMonsterId)
{
@MG@
}
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
@UR@
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
@CR@
}
__forceinline int AITHINK_GetSquaredDistance(D2UnitStrc* pUnit, D2UnitStrc* pOther)
{
    const int nY = CLIENTS_GetUnitY(pOther);
    const int nX = CLIENTS_GetUnitX(pOther);
    return sub_0000000140413030(pUnit, nX, nY);
}
'''
aip.LOC['y']='    const int nDistance = pAiTickParam->nTargetDistance;\n    int nSeenDistance = pAiTickParam->nTargetDistance;\n'
DE2=["""    if (pUnit->dwUnitType == 0)
        return pUnit->mode == 0 || pUnit->mode == 17;
    if (pUnit->dwUnitType == 1)
        return pUnit->mode == 0 || pUnit->mode == 12;
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;""","""    if (pUnit->dwUnitType == 0)
    {
        if (pUnit->mode == 0 || pUnit->mode == 17)
            return 1;
    }
    else if (pUnit->dwUnitType == 1)
    {
        if (pUnit->mode == 0 || pUnit->mode == 12)
            return 1;
    }
    else if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;""","""    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }""","""    int bDead;
    if (pUnit->dwUnitType == 0)
        bDead = pUnit->mode == 0 || pUnit->mode == 17;
    else if (pUnit->dwUnitType == 1)
        bDead = pUnit->mode == 0 || pUnit->mode == 12;
    else
        bDead = pUnit->secondaryFlags & 0x4000000;
    return bDead != 0;"""]
def REC(n): return 'pRecord%d'%n
if W and W[0]=='1404AEC40':
    Q['game']=Q['game'].replace('    int frame;                              // 0x170\n','    int frame;                              // 0x170\n    char unk0x174[0x2230 - 0x174];\n'+LISTS)
    if 'struct D2UnitStrc;' not in Q['game']: Q['game']='struct D2UnitStrc;\n'+Q['game']
    if 'pListNext' not in Q['unit']: Q['unit']=Q['unit'].replace('    char unk0x150[0x1BD - 0x150];','    char unk0x150[0x158 - 0x150];\n    struct D2UnitStrc* pListNext;           // 0x158\n    char unk0x160[0x1BD - 0x160];')
    if 'dwOwnerGUID;' not in Q['unit']: Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xE8 - 0x90];\n    int dwOwnerType;                        // 0xE8\n    int dwOwnerGUID;                        // 0xEC\n    char unk0xF0[0x100 - 0xF0];')
    P=lambda r,n:'pRecord%d->wAiParam[%d][nDifficulty]'%(r,n)
    AX={}
    if os.environ.get('PF2'):
        P=lambda r,n:'AI_GetRecordParam(pRecord%d, %d, nDifficulty)'%(r,n)
        IMP+='@KT@ AI_GetRecordParam(const D2MonStatsTxt* pRecord, int nIndex, @KN@ nDifficulty)\n{\n    return pRecord->wAiParam[nIndex][nDifficulty];\n}\n'
        AX=dict(KT=['inline int','__forceinline int','inline short'],KN=['int','unsigned char','unsigned int','unsigned long long'])
    B='''
@RD@    @C0@
        D2UnitStrc* pOther = SUNIT_GetServerUnit(pGame, 1, pAiControl->dwAiParam[0]);
        if (!pOther || (pOther->dwFlags & 0x10000) || SUNIT_IsDead(pOther) || SUNIT_GetOwner(pGame, pOther) || STATLIST_GetUnitAlignment(pOther) != 0)
        {
            AIGENERAL_GetAiControlFromUnit(pUnit)->dwAiParam[0] = -1;
        }
        else
        {
            if (AITHINK_GetSquaredDistance(pUnit, pOther) > R1_0 * R1_0)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pOther, 0);
                return;
            }
            if (pMonStatsTxt->nSkill[0] >= 0)
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pOther, 0, 0);
                return;
            }
        }
    }
    if (bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && sub_0000000140281450(pUnit) < R0_0)
        {
            sub_000000014042D9E0(pUnit, R0_1, pMonStatsTxt->nSkill[0], (signed char)pMonStatsTxt->nSkillMode[0]);
            return;
        }
        if (@CHF@ < R2_1 && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 5, 1))
            return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && @CHF@ < R0_2)
    {
        sub_000000014042D9E0(pUnit, R0_1, pMonStatsTxt->nSkill[0], (signed char)pMonStatsTxt->nSkillMode[0]);
        return;
    }
    if (nDistance < R2_0 && @CHF@ < R2_1)
    {
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 5, 0);
        return;
    }
    if (pMonStatsTxt->nSkill[3] >= 0)
    {
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);
        if (pSeen)
        {
            if (nSeenDistance < R2_2)
            {
                if (@CHF@ < R2_3)
                {
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pSeen, 0, 0);
                    return;
                }
            }
            else if (nSeenDistance < R3_2)
            {
                if (@CHF@ < R3_3)
                {
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pSeen, 0, 0);
                    return;
                }
            }
        }
    }
    if (@CHF@ < 33)
    {
        AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pTarget, 4);
        return;
    }
    if (@CHF@ < 20)
    {
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 8);
        return;
    }
    IDLE(10);
'''
    B=re.sub(r'\bR(\d)_(\d)\b',lambda m:P(int(m[1]),int(m[2])),B)
    F('1404AEC40','AITHINK_Fn122_Imp: goes to the engine it was given and mans it; otherwise jumps about, throws fire and strolls.',['wCTAKMN','wCTKAMN','wCTAMNK','wCTAKNM','wCTAMKN','xCTAKMN','DwCTAKMN'.replace('Dw','y'),'yCTKAMN'],B,extra=IMP+DEAD+OWN+GETU,rp=[0,1,4,5,9,13,14],axes=dict(**AX,C0=['if (pAiControl->dwAiParam[0] != -1 && STATLIST_GetUnitAlignment(pUnit) == 0)\n    {','const int nEngine = pAiControl->dwAiParam[0];\n    if (nEngine != -1 && STATLIST_GetUnitAlignment(pUnit) == 0)\n    {','if ((unsigned int)pAiControl->dwAiParam[0] != 0xFFFFFFFF && STATLIST_GetUnitAlignment(pUnit) == 0)\n    {','if (!(pAiControl->dwAiParam[0] == -1) && !STATLIST_GetUnitAlignment(pUnit))\n    {'],RD=['    D2MonStatsTxt* pRecord0 = MONSTERMODE_GetMonStatsTxtRecord(pGame, 492);\n    D2MonStatsTxt* pRecord1 = MONSTERMODE_GetMonStatsTxtRecord(pGame, 493);\n    D2MonStatsTxt* pRecord2 = MONSTERMODE_GetMonStatsTxtRecord(pGame, 494);\n    D2MonStatsTxt* pRecord3 = MONSTERMODE_GetMonStatsTxtRecord(pGame, 495);\n','    D2MonStatsTxt* pRecord0 = (D2MonStatsTxt*)sub_000000014006CAE0(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, 492));\n    D2MonStatsTxt* pRecord1 = (D2MonStatsTxt*)sub_000000014006CAE0(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, 493));\n    D2MonStatsTxt* pRecord2 = (D2MonStatsTxt*)sub_000000014006CAE0(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, 494));\n    D2MonStatsTxt* pRecord3 = (D2MonStatsTxt*)sub_000000014006CAE0(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, 495));\n'],VB=VB,MG=MG,CR=CR,DE=DE+DE2,GU=['__forceinline','inline'],DF=['inline','__forceinline'],UR=['int sub_000000014042D9E0(D2UnitStrc* pUnit, int nRadius, int nSkillId, int nMode);   // 0x000000014042D9E0']),needs='life server walkaway selcol walkclose attack walkf walkfn unitxy',limit=1000)
