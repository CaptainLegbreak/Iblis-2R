import sys; sys.path.insert(0,'/home/claude/s')
_c27=sys.argv; sys.argv=['f26.py','NONE']
exec(open('/home/claude/s/f/f26.py').read())
sys.argv=_c27; W=sys.argv[1:]
if 'nTypeFlags' not in Q['unit']:
    Q['unit']=Q['unit'].replace('    char unk0x00[0x38];\n    D2AiControlStrc*','    char unk0x00[0x1A];\n    unsigned short nTypeFlags;              // 0x1A\n    char unk0x1C[0x38 - 0x1C];\n    D2AiControlStrc*')
SHAM='''struct D2FallenShamanArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    char unk0x08[0x20 - 0x08];
    int nMaxDistance;                       // 0x20
    char unk0x24[0x34 - 0x24];
    int nCounter;                           // 0x34
    char unk0x38[0x68 - 0x38];
};
@CBP@
bool sub_0000000140280D90(D2UnitStrc* pUnit);   // 0x0000000140280D90
void sub_0000000140494AD0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, void* pContext, void* pfnCallback);   // 0x0000000140494AD0
int sub_000000014042C2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x000000014042C2B0
@AF@ void AIUTIL_FindBossTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback)
{
    sub_0000000140494AD0(pGame, pUnit, nullptr, pContext, pfnCallback);
}
@AF@ void AIUTIL_FindBossTarget2(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext)
{
    void* pfnCallback = (void*)sub_00000001404977F0;
    void* pUnused = nullptr;
    sub_0000000140494AD0(pGame, pUnit, pUnused, pContext, pfnCallback);
}
inline int MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    return @MF@;
}
'''
aip.LOC['Y']='    int nDistance = pAiTickParam->nTargetDistance;\n'
aip.LOC['w']='    const int nDistance = pAiTickParam->nTargetDistance;\n    int nSeenDistance = nDistance;\n'
aip.LOC['x']='    int nSeenDistance = pAiTickParam->nTargetDistance;\n    const int nDistance = nSeenDistance;\n'
F('140497A70','AITHINK_Fn013_FallenShaman: raises its dead, urges on its band, throws fire at a near target, and otherwise circles it.',['YTAMN','YTANM','YTMAN','wTAMN','wTANM','xTAMN'],'''
    if (pAiTickParam->bCombat && CH(2))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    D2FallenShamanArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.nMaxDistance = PARAM(3) * PARAM(3);
    tArgs.nCounter = 0;
    // The third argument isn't used; its value here isn't known.
    if (sub_0000000140280D90(pUnit))
        @AD@
    else if (@UQ@)
        sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404977F0, 1);
    else
        sub_0000000140414A50(pGame, pUnit, &tArgs, nullptr, 8);
    if (CH(0))
    {
        AiCommand tCommand;
        tCommand.nCommand = 1;
        sub_00000001403399D0(pGame, pUnit, &tCommand);
    }
    D2UnitStrc* pFallen = tArgs.pResult;
    if (pFallen && tArgs.nCounter && CH(0) && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], pFallen, 0, 0))
    {
        sub_000000014042C2B0(pGame, pUnit, pMonStatsTxt->nSkill[0], (unsigned long long)pFallen);
        return;
    }
    if (pTarget && nDistance < PARAM(4) && CH(1))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
        return;
    }
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &@SN@, nullptr);
    if (pSeen && @SN@ < PARAM(4) && CH(1))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pSeen, 0, 0);
        return;
    }
    if (CH(2))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        return;
    }
    IDLE(10);
''',extra=SHAM,okx=lambda c:c['SN']==(c['ORD']>=3),axes=dict(AD=['sub_0000000140494AD0(pGame, pUnit, nullptr, &tArgs, (void*)sub_00000001404977F0);','AIUTIL_FindBossTarget(pGame, pUnit, &tArgs, (void*)sub_00000001404977F0);','AIUTIL_FindBossTarget2(pGame, pUnit, &tArgs);'],AF=['__forceinline','inline'],SN=['nDistance','nSeenDistance'],CBP=['int sub_00000001404977F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pArgs);   // 0x00000001404977F0'],MF=['pUnit->pMonsterData->nTypeFlags & nFlag','(pUnit->pMonsterData->nTypeFlags & nFlag) != 0'],UQ=['MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 8) && !MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 4)']),needs='findcb command attack selcol',limit=1500)
