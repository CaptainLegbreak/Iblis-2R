import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
DIE='''@DF@ void AITHINK_Die(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlags |= 0x20000;
    AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
}
'''
DA=dict(DF=['inline','__forceinline'])
HEAD='''
    if (!pTarget)
    {
        AITHINK_Die(pGame, pUnit);
        return;
    }
    if (nDistance > PARAM(0))
    {
        AITHINK_Die(pGame, pUnit);
        return;
    }
    if (pAiControl->dwAiParam[0] >= PARAM(1))
    {
        AITHINK_Die(pGame, pUnit);
        return;
    }
'''
OT=['TDMKN','TDKMN','TDKNM','DTMKN','TDNKM','tDKMN','TDkMN','TDKmN']
F('1404A94D0','AITHINK_Fn077_TrapMissile: shoots at the target a number of times, and dies when it is gone, too far away or shot out.',OT,HEAD+'''
    if (!pAiControl->dwAiParam[1])
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        ++pAiControl->dwAiParam[0];
        pAiControl->dwAiParam[1] = 1;
        return;
    }
    pAiControl->dwAiParam[1] = 0;
    IDLE(PARAM(2));
''',extra=DIE,axes=DA)
F('1404A9B60','AITHINK_Fn080_TrapPoison: uses its skill on the target a number of times, and dies when it is gone, too far away or done.',OT,HEAD+'''
    @SK@
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], @SI@, pTarget, 0, 0);
        ++pAiControl->dwAiParam[0];
        pAiControl->dwAiParam[1] = 1;
        return;
    }
    pAiControl->dwAiParam[1] = 0;
    IDLE(PARAM(2));
''',extra=DIE,axes=dict(DA,SK=['const short nSkillId = pMonStatsTxt->nSkill[0];\n    if (nSkillId >= 0 && !pAiControl->dwAiParam[1])','if (pMonStatsTxt->nSkill[0] >= 0 && !pAiControl->dwAiParam[1])'],SI=['pMonStatsTxt->nSkill[0]']))
F('1404AA170','AITHINK_Fn083_MosquitoNest: lets out a mosquito every so often near a target, and dies when its brood is spent.',['TKMN','TMKN','TMNK','TNMK','TNKM','KTMN'],'''
    if (pAiTickParam->nTargetDistance <= PARAM(1))
    {
        if (pAiControl->dwAiParam[1] > PARAM(0))
        {
            AITHINK_Die(pGame, pUnit);
            return;
        }
        if (pMonStatsTxt->nSkill[0] >= 0 && pGame->frame > pAiControl->dwAiParam[0]
            && MONSTERSPAWN_CanSpawnMonster(pGame->nVersion, 0x14E, UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit)))
        {
            pAiControl->dwAiParam[0] = pGame->frame + PARAM(2);
            ++pAiControl->dwAiParam[1];
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
    }
    IDLE(25);
''',extra=DIE,axes=DA)
F('14049FF10','AITHINK_Fn038_MaggotLarva: bites every other time in combat, and otherwise crawls up to its target.',['TAKMN','TAKNM','TAMKN','TKAMN','TAkMN','TAkmN','tAkMN','TAkNM','TAKmN','tAKMN','TANKM','TAMNK','TANMK'],'''
    if (pAiTickParam->bCombat)
    {
@BB@
        return;
    }
    pAiControl->dwAiParam[0] = 0;
    if (AI_RollPercentage(pUnit) < PARAM(2))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 1);
        return;
    }
    IDLE(PARAM(3));
''',extra='inline int AI_Param(D2MonStatsTxt* pMonStatsTxt, int nParam, @PT@ nDifficulty)\n{\n    return pMonStatsTxt->wAiParam[nParam][nDifficulty];\n}\ninline void AITACTICS_Stall(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxt, int nParam, @PT@ nDifficulty)\n{\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[nParam][nDifficulty]);\n}\n',axes=dict(BB=['        if (pAiControl->dwAiParam[0] || AI_RollPercentage(pUnit) >= pMonStatsTxt->wAiParam[0][nDifficulty])\n        {\n            pAiControl->dwAiParam[0] = 0;\n            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);\n        }\n        else\n        {\n            pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n        }', '        if (pAiControl->dwAiParam[0] || !(AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty]))\n        {\n            pAiControl->dwAiParam[0] = 0;\n            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);\n            return;\n        }\n        pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);', '        const int nStall = pMonStatsTxt->wAiParam[1][nDifficulty];\n        if (!pAiControl->dwAiParam[0] && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])\n        {\n            pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n        pAiControl->dwAiParam[0] = 0;\n            sub_000000014042C5B0(pGame, pUnit, nStall);', '        if (!pAiControl->dwAiParam[0])\n        {\n            if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])\n            {\n                pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n                return;\n            }\n        }\n        pAiControl->dwAiParam[0] = 0;\n            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);', '        if (!pAiControl->dwAiParam[0] && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])\n        {\n            pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n        pAiControl->dwAiParam[0] = 0;\n        AITACTICS_Stall(pGame, pUnit, pMonStatsTxt, 1, nDifficulty);', '        if (!pAiControl->dwAiParam[0] && AI_RollPercentage(pUnit) < AI_Param(pMonStatsTxt, 0, nDifficulty))\n        {\n            pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n        pAiControl->dwAiParam[0] = 0;\n        sub_000000014042C5B0(pGame, pUnit, AI_Param(pMonStatsTxt, 1, nDifficulty));', '        if (!pAiControl->dwAiParam[0] && AI_RollPercentage(pUnit) < AI_Param(pMonStatsTxt, 0, nDifficulty))\n        {\n            pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n        pAiControl->dwAiParam[0] = 0;\n            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);', '        if (!pAiControl->dwAiParam[0] && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])\n        {\n            pAiControl->dwAiParam[0] = 1;\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n        pAiControl->dwAiParam[0] = 0;\n        sub_000000014042C5B0(pGame, pUnit, AI_Param(pMonStatsTxt, 1, nDifficulty));'],PT=['unsigned char','unsigned int','int','unsigned long long']))
F('1404A0310','AITHINK_Fn040_MaggotEgg: hatches with its skill once, and is gone the next time it thinks.',['TAKMN','TAKNM','TAMKN'],'''
    if (pMonStatsTxt->nSkill[0] >= 0 && pAiControl->dwAiParam[0] != 1 && AI_RollPercentage(pUnit) < PARAM(1))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(0));
        pAiControl->dwAiParam[0] = 1;
        return;
    }
    if (pAiControl->dwAiParam[0] == 1)
        SUNITDMG_KillMonster(pGame, pUnit, SUNIT_GetTargetUnit(pGame, pUnit), 1);
    IDLE(PARAM(0));
''',needs='refresh target',extra='''inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    return GetPathTarget(pUnit);
}
''')
F('1404A71A0','AITHINK_Fn069_VileDog: waits once, then bites in combat and walks up to its target otherwise.',['TCAKMN','TCAKNM','CTAKMN'],'''
    if (!pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = 1;
        IDLE(5);
        return;
    }
    @RL@
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(2))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(10);
''',axes=dict(RL=['']))
COORD='''int sub_00000001404A9670(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404A9670
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    D2CoordStrc tCoord;                     // 0x10
};
@GC@'''
for va,n,ax_,side in (('1404A9750','078_TrapRightArrow','nX','column'),('1404A9940','079_TrapLeftArrow','nY','row')):
    F(va,'AITHINK_Fn%s: shoots an arrow at a target that stands in its %s.'%(n,side),['DTKMN','NDTKM','DTMNK','tDKMN','DtKMN','DTKmN','NDtKM'],'''
    if (nDistance < PARAM(0) || nDistance > PARAM(1))
    {
        IDLE(40);
        return;
    }
    D2CoordStrc tUnitCoord;
    UNITS_GetCoords(pUnit, &tUnitCoord);
    D2CoordStrc tTargetCoord;
    UNITS_GetCoords(pTarget, &tTargetCoord);
@SH@
'''.replace('PARAM(','PARAM('),extra=COORD.replace('int sub_0','int sub_0'),needs='assert game',axes=dict(GC=['inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        *pCoord = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XY@\n        }\n        else\n        {\n            pCoord->nX = 0;\n            pCoord->nY = 0;\n        }\n        break;\n    }\n}\n', 'inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        pCoord->nX = ((D2StaticPathStrc*)pUnit->pPath)->tCoord.nX;\n        pCoord->nY = ((D2StaticPathStrc*)pUnit->pPath)->tCoord.nY;\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XY@\n        }\n        else\n        {\n            pCoord->nX = 0;\n            pCoord->nY = 0;\n        }\n        break;\n    }\n}\n', 'inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        {\n            const D2CoordStrc tStatic = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;\n            pCoord->nX = tStatic.nX;\n            pCoord->nY = tStatic.nY;\n        }\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XY@\n        }\n        else\n        {\n            pCoord->nX = 0;\n            pCoord->nY = 0;\n        }\n        break;\n    }\n}\n', 'inline D2CoordStrc UNITS_GetCoordsV(D2UnitStrc* pUnit)\n{\n    D2CoordStrc tCoord;\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        tCoord = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XV@\n        }\n        else\n        {\n            tCoord.nX = 0;\n            tCoord.nY = 0;\n        }\n        break;\n    }\n    return tCoord;\n}\ninline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    *pCoord = UNITS_GetCoordsV(pUnit);\n}\n', 'inline D2CoordStrc UNITS_GetCoordsV(D2UnitStrc* pUnit)\n{\n    D2CoordStrc tCoord;\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        tCoord.nX = ((D2StaticPathStrc*)pUnit->pPath)->tCoord.nX;\n        tCoord.nY = ((D2StaticPathStrc*)pUnit->pPath)->tCoord.nY;\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XV@\n        }\n        else\n        {\n            tCoord.nX = 0;\n            tCoord.nY = 0;\n        }\n        break;\n    }\n    return tCoord;\n}\ninline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    *pCoord = UNITS_GetCoordsV(pUnit);\n}\n', 'inline D2CoordStrc UNITS_GetCoordsV(D2UnitStrc* pUnit)\n{\n    D2CoordStrc tCoord;\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        {\n            const D2CoordStrc tStatic = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;\n            tCoord.nX = tStatic.nX;\n            tCoord.nY = tStatic.nY;\n        }\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XV@\n        }\n        else\n        {\n            tCoord.nX = 0;\n            tCoord.nY = 0;\n        }\n        break;\n    }\n    return tCoord;\n}\ninline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    *pCoord = UNITS_GetCoordsV(pUnit);\n}\n', 'inline void UNITS_GetCoordsP(D2UnitStrc* pUnit, int* pX, int* pY)\n{\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        *pX = ((D2StaticPathStrc*)pUnit->pPath)->tCoord.nX;\n        *pY = ((D2StaticPathStrc*)pUnit->pPath)->tCoord.nY;\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XP@\n        }\n        else\n        {\n            *pX = 0;\n            *pY = 0;\n        }\n        break;\n    }\n}\ninline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    UNITS_GetCoordsP(pUnit, &pCoord->nX, &pCoord->nY);\n}\n', 'inline void UNITS_GetCoordsP(D2UnitStrc* pUnit, int* pX, int* pY)\n{\n    D2_ASSERT(pUnit);\n    switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        {\n            const D2CoordStrc tStatic = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;\n            *pX = tStatic.nX;\n            *pY = tStatic.nY;\n        }\n        break;\n    default:\n        if (pUnit->pPath)\n        {\n            @XP@\n        }\n        else\n        {\n            *pX = 0;\n            *pY = 0;\n        }\n        break;\n    }\n}\ninline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)\n{\n    UNITS_GetCoordsP(pUnit, &pCoord->nX, &pCoord->nY);\n}\n'],XV=['tCoord.nX = pUnit->pPath->nXPos;\n            tCoord.nY = pUnit->pPath->nYPos;', 'tCoord.nY = pUnit->pPath->nYPos;\n            tCoord.nX = pUnit->pPath->nXPos;'],XP=['*pX = pUnit->pPath->nXPos;\n            *pY = pUnit->pPath->nYPos;', '*pY = pUnit->pPath->nYPos;\n            *pX = pUnit->pPath->nXPos;'],SH=['    if (@AB@ <= 2 && pGame->frame > pAiControl->dwAiParam[0])\n    {\n        pAiControl->dwAiParam[0] = @SU@;\n        if (sub_00000001404A9670(pGame, pUnit) != 1)\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n        if (pMonStatsTxt->nSkill[0] >= 0)\n        {\n            pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[3][nDifficulty] + pGame->frame;\n            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);\n            return;\n        }\n    }\n    sub_000000014042C5B0(pGame, pUnit, 30);', '    if (@AB@ <= 2 && pGame->frame > pAiControl->dwAiParam[0])\n    {\n        pAiControl->dwAiParam[0] = @SU@;\n        if (sub_00000001404A9670(pGame, pUnit) == 1)\n        {\n            if (pMonStatsTxt->nSkill[0] >= 0)\n            {\n                pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[3][nDifficulty] + pGame->frame;\n                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);\n                return;\n            }\n        }\n        else\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            return;\n        }\n    }\n    sub_000000014042C5B0(pGame, pUnit, 30);'],XY=['pCoord->nX = pUnit->pPath->nXPos;\n            pCoord->nY = pUnit->pPath->nYPos;','pCoord->nY = pUnit->pPath->nYPos;\n            pCoord->nX = pUnit->pPath->nXPos;'],AB=['abs(tUnitCoord.%s - tTargetCoord.%s)'%(ax_,ax_)],SU=['pMonStatsTxt->wAiParam[2][nDifficulty] + pGame->frame','pGame->frame + pMonStatsTxt->wAiParam[2][nDifficulty]']))
