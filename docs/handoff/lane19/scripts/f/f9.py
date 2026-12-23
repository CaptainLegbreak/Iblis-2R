import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('1404A0CF0','AITHINK_Fn046_ElementalBeast: wakes when a target is near or something hits it, closes in, and blows itself up in combat.',['DCTAKMN','DCTAKNM','DCTANKM','dCTANKM','DcTANKM','dcTANKM','DCTANkM','DCTANKm','DCtANKM','dCTAKMN','DcTAKMN','dcTAKMN'],'''
    const int nState = pAiControl->dwAiParam[0];
    if (nState == 2)
    {
        SUNITDMG_KillMonster(pGame, pUnit, pTarget, 1);
        return;
    }
    if (!nState)
    {
        if (nDistance < PARAM(1) || AIUTIL_IsGettingHit(pUnit))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
            pAiControl->dwAiParam[0] = 1;
            return;
        }
    }
    @E@if (@S@ == 1)
    {
        if (!bCombat)
        {
            if (AI_RollPercentage(pUnit) < PARAM(0))
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
                return;
            }
            AITACTICS_WalkCloseToUnit(pGame, pUnit, 8);
            return;
        }
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
        EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 0, pGame->frame + 1, 0, 0, 0);
        pAiControl->dwAiParam[0] = 2;
        return;
    }
    IDLE(PARAM(2)));
'''.replace('PARAM(2)))','PARAM(2))'),axes=dict(E=['','else '],S=['nState','pAiControl->dwAiParam[0]']))
F('1404A0EE0','AITHINK_Fn047_FlyingScimitar: attacks or circles in combat, and otherwise steps back or closes in.',['TCAMN','TCANM','CTAMN'],'''
    @P@if (bCombat)
    {
        if (@Q@ < PARAM(1))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (AI_RollPercentage(pUnit) < PARAM(3))
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 2, 0);
            return;
        }
        @I@
    }
    @L@if (@Q@ < PARAM(0))
    {
        sub_000000014042D620(pGame, pUnit, pTarget, 2, 8, 1);
        return;
    }
    @L@if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(2));
''',axes=dict(P=[''],Q=['AI_RollPercentage(pUnit)'],L=[''],I=['sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[2][nDifficulty]);\n        return;'],SK=['']),needs='')
for va,c,nm,d,cmp_,mid,early,late in (('1404A04C0','AITHINK_Fn043_FoulCrowNest: lets out a crow every so often near a target, and dies when its brood is spent.',0xCE,20,'>=','','pAiControl->dwAiParam[0] = pGame->frame;\n        ',''),
  ('1404A0A60','AITHINK_Fn045_Sarcophagus: lets out a mummy every so often near a target, and dies when its brood is spent.',0xE4,25,'>','','','pAiControl->dwAiParam[0] = pGame->frame;\n            ')):
    F(va,c,['TANKM'],'''
    if (@DD@ > %d)
    {
        IDLE(25);
        return;
    }
    if (pAiControl->dwAiParam[1] %s PARAM(2))
    {
        pUnit->dwFlags |= 0x20000;
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return;
    }
    int nElapsed = pGame->frame - pAiControl->dwAiParam[0];
    if (nElapsed < 0)
        nElapsed = -nElapsed;
    if (pMonStatsTxt->nSkill[0] >= 0 && nElapsed >= PARAM(0))
    {
        %sif (MONSTERSPAWN_CanSpawnMonster(pGame->nVersion, 0x%X, UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit)))
        {
            %s++pAiControl->dwAiParam[1];
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
    }
    @RI@
'''%(d,cmp_,early,nm,late),axes=dict(DD=['pAiTickParam->nTargetDistance'],RI=['sub_000000014042C5B0(pGame, pUnit, AI_RollLimited(pUnit, 10) + 20);', 'const int nMin = 20;\n    const int nMax = 30;\n    sub_000000014042C5B0(pGame, pUnit, nMin + AI_RollUnitSeed(pUnit) % (nMax - nMin));', 'int nRange = 10;\n    int nBase = nRange * 2;   // 20 to 29 frames\n    sub_000000014042C5B0(pGame, pUnit, nBase + AI_RollUnitSeed(pUnit) % nRange);', 'sub_000000014042C5B0(pGame, pUnit, SEED_RollLimited(&pUnit->pSeed, 10) + 20);', 'sub_000000014042C5B0(pGame, pUnit, 20 + SEED_RollLimitedP(&pUnit->pSeed, 10));', 'sub_000000014042C5B0(pGame, pUnit, (unsigned char)(AI_RollUnitSeed(pUnit) % 10) + 20);', 'sub_000000014042C5B0(pGame, pUnit, (short)(AI_RollUnitSeed(pUnit) % 10 + 20));', 'unsigned int nFrames = AI_RollUnitSeed(pUnit);\n    nFrames %= 10;\n    nFrames += 20;\n    sub_000000014042C5B0(pGame, pUnit, nFrames);', 'const unsigned int nRoll = AI_RollUnitSeed(pUnit);\n    sub_000000014042C5B0(pGame, pUnit, nRoll - nRoll / 10 * 10 + 20);', 'const unsigned int nRoll = AI_RollUnitSeed(pUnit);\n    const unsigned int nTens = nRoll / 10;\n    sub_000000014042C5B0(pGame, pUnit, nRoll - 10 * nTens + 20);', 'AITACTICS_IdleRange(pGame, pUnit, 20, 10);', 'sub_000000014042C5B0(pGame, pUnit, (int)((unsigned long long)AI_RollUnitSeed(pUnit) % 10ull) + 20);', 'sub_000000014042C5B0(pGame, pUnit, (int)(float)20 + AI_RollLimited(pUnit, 10));', 'int nFrames;\n    AI_RollTo(pUnit, 10, &nFrames);\n    sub_000000014042C5B0(pGame, pUnit, nFrames + 20);', 'int nFrames = 20;\n    nFrames += AI_RollUnitSeed(pUnit) % 10;\n    sub_000000014042C5B0(pGame, pUnit, nFrames);'],LB=['    if (!(nMax & (nMax - 1)))\n        return AI_RollUnitSeed(pUnit) & (nMax - 1);\n    return AI_RollUnitSeed(pUnit) % nMax;\n','    const unsigned int nRoll = AI_RollUnitSeed(pUnit) % nMax;\n    return nRoll;\n']),limit=2400,rp=[0],extra='inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, unsigned int nMax)\n{\n@LB@}\ninline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)\n{\n    if (nMax <= 0)\n        return 0;\n    if (!(nMax & (nMax - 1)))\n        return AI_RollSeed(pSeed) & (nMax - 1);\n    return AI_RollSeed(pSeed) % nMax;\n}\ninline unsigned int SEED_RollLimitedP(D2SeedStrc* pSeed, unsigned int nMax)\n{\n    unsigned int nResult = 0;\n    if (nMax > 0)\n    {\n        if (nMax & (nMax - 1))\n            nResult = AI_RollSeed(pSeed) % nMax;\n        else\n            nResult = AI_RollSeed(pSeed) & (nMax - 1);\n    }\n    return nResult;\n}\ninline void AI_RollTo(D2UnitStrc* pUnit, int nMax, int* pResult)\n{\n    *pResult = AI_RollUnitSeed(pUnit) % nMax;\n}\n__forceinline void AITACTICS_IdleRange(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMin, int nRange)\n{\n    sub_000000014042C5B0(pGame, pUnit, nMin + AI_RollUnitSeed(pUnit) % nRange);\n}\ninline unsigned long long AI_RollUnitSeed64(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) % 10;\n}\ninline int AI_RollRange(D2UnitStrc* pUnit, int nMin, int nMax)\n{\n    return nMin + AI_RollLimited(pUnit, nMax - nMin);\n}\n')
