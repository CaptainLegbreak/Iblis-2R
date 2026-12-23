import sys; sys.path.insert(0,'/home/claude/s')
from ai import *
B='assert %s seed unit roll tick '
std=B%'gamef'+'mode idle walk'
AI('1404ACE10','AI think: after a pause it attacks once the pause is over; it starts one in combat, and otherwise walks to its\ntarget at the AI parameter\'s chance.','''
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (pAiControl->dwAiParam[0])
    {
        if (pGame->frame > pAiControl->dwAiParam[0])
        {
            Attack(pGame, pUnit, 0, pTarget);
            return;
        }
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    if (bCombat)
        pAiControl->dwAiParam[0] = pGame->frame + pMonStatsTxt->wAiParam[4][nDifficulty];
    else if (RollPercent(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty])
    {
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 0);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
''',std.replace('gamef','game'))
AI('1404AD9E0','AI think: attacks in one of two modes in combat, walks to its target otherwise, and now and then idles.','''
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int bCombat = pAiTickParam->bCombat;
    D2_ASSERT(pUnit);
    if (bCombat)
    {
        if (RollPercent(pUnit) < 95)
        {
            ITEMS_RollRandomNumber(pUnit);   // the result is not used
            Attack(pGame, pUnit, 5, pTarget);
            return;
        }
    }
    else if (RollPercent(pUnit) < 89)
    {
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 0);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, 10);
''',std)
AI('1404A8270','AI think: in combat, attacks at the first AI parameter\'s chance or idles for the second; out of combat walks to its\ntarget at the third one\'s chance or idles for the fourth.','''
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned long long nDifficulty = pAiTickParam->nDifficulty;
    if (pAiTickParam->bCombat)
    {
        if (RollPercent(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])
            Attack(pGame, pUnit, 4, pTarget);
        else
            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    if (RollPercent(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty])
    {
        GetMonsterSpeed(pUnit)->nVelocity = 13;
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[3][nDifficulty]);
''',std,'''struct D2MonsterSpeedStrc
{
    char unk0x00[0x20];
    int nVelocity;                          // 0x20
};
inline D2MonsterSpeedStrc* GetMonsterSpeed(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData ? (D2MonsterSpeedStrc*)pUnit->pMonsterData->pSkills : nullptr;
}
''')
AI('1404A71A0','AI think: idles five frames at first; then attacks or idles in combat, and walks to its target or idles otherwise.','''
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int bCombat = pAiTickParam->bCombat;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (!pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = 1;
        sub_000000014042C5B0(pGame, pUnit, 5);
        return;
    }
    if (bCombat)
    {
        if (RollPercent(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])
            Attack(pGame, pUnit, 4, pTarget);
        else
            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    if (RollPercent(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty])
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
    else
        sub_000000014042C5B0(pGame, pUnit, 10);
''',std)
AI('14049FF10','AI think: in combat, attacks every other time at the first AI parameter\'s chance; out of combat walks to its target.','''
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned long long nDifficulty = pAiTickParam->nDifficulty;
    if (pAiTickParam->bCombat)
    {
        if (!pAiControl->dwAiParam[0] && RollPercent(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])
        {
            pAiControl->dwAiParam[0] = 1;
            Attack(pGame, pUnit, 4, pTarget);
            return;
        }
        pAiControl->dwAiParam[0] = 0;
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    pAiControl->dwAiParam[0] = 0;
    if (RollPercent(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty])
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 1);
    else
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[3][nDifficulty]);
''',std)
AI('1404A0310','AI think: casts its skill once at the second AI parameter\'s chance, then dies; until then it idles.','''
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned long long nDifficulty = pAiTickParam->nDifficulty;
    if (pMonStatsTxt->nSkill1 >= 0 && pAiControl->dwAiParam[0] != 1 && RollPercent(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])
    {
        UseSkill((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->nSkill1Mode, pMonStatsTxt->nSkill1, (Unit*)pTarget, 0, 0, 0);
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->wAiParam[0][nDifficulty]);
        pAiControl->dwAiParam[0] = 1;
        return;
    }
    if (pAiControl->dwAiParam[0] == 1)
    {
        sub_0000000140378760(pGame, pUnit);
        SUNITDMG_KillMonster(pGame, pUnit, GetPathTarget(pUnit), 1);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[0][nDifficulty]);
''','assert gamef seed unit roll tick idle skill refresh wait2 kill target')
AI('1404A8F20','AI think: a monster in state 3 or 19 sends its target on to its group; then it attacks, walks or idles by its AI parameters.','''
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (IsLeader(pUnit))
    {
        AiCommand tCommand;
        tCommand.nCommand = 1;
        tCommand.nTargetType = pTarget ? pTarget->dwUnitType : 6;
        tCommand.nTargetId = pTarget ? pTarget->dwUnitId : -1;
        sub_00000001403399D0(pGame, pUnit, &tCommand);
        if (!bCombat)
            sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        else
            Attack(pGame, pUnit, 4, pTarget);
        return;
    }
    const int nRoll = RollPercent(pUnit);
    if (bCombat)
    {
        if (nRoll < pMonStatsTxt->wAiParam[0][nDifficulty])
            Attack(pGame, pUnit, 4, pTarget);
        else
            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[2][nDifficulty]);
        return;
    }
    if (nRoll < pMonStatsTxt->wAiParam[1][nDifficulty])
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
    else
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[3][nDifficulty]);
''',std+' command cmdset','''inline bool IsLeader(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return false;
    return pUnit->pMonsterData->nAiState == 3 || pUnit->pMonsterData->nAiState == 19;
}
''')
AI('140497EE0','AI think: told to, the monster casts its skill at what its path leads to and waits 30 frames; otherwise it goes back to\nits earlier state.','''
    AiCommand* pCommand = sub_0000000140339B40(pGame, pUnit, 10);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (pCommand->bDone)
    {
        D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
        if (pMonStatsTxt->nSkill1 >= 0)
        {
            sub_0000000140378760(pGame, pUnit);
            D2_ASSERT(pUnit);
            UseSkill((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->nSkill1Mode, pMonStatsTxt->nSkill1, (Unit*)GetPathTarget(pUnit), 0, 0, 0);
            sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 30);
            pCommand->bDone = 0;
            return;
        }
    }
    const int nSaved = pAiControl->dwAiParam[2];
    sub_0000000140441530((Game_14049DED0*)pGame, (Unit_14049DED0*)pUnit, (AiData_14049DED0*)pAiControl, *(int*)pAiControl);
    pAiControl->dwAiParam[2] = nSaved;
    sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 1);
''','assert gamef seed unit tick skill refresh wait aistate target command cmdget')
