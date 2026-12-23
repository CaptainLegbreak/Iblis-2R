import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
for _k in ('unit','mode','hit'): Q[_k]=Q[_k].replace('dwMode','mode')
Q['tables']=Q['tables'].replace('inline D2DataTablesStrc* DATATBLS','__forceinline D2DataTablesStrc* DATATBLS')
H_BITS=H_STATE[:H_STATE.index('__forceinline int STATES_CheckState')]
Q['room']+='int sub_000000014037A5F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0\n'
F('140492DD0','Strikes with its spell after a while beside a target that stands still, blinks to one far off, and otherwise walks up or stalls.',['TDMN','TDNM','TMND','DTMN','NTDM','TNDM','TKDMN','TDKMN'],'''
    @AW@
    {
        ++pAiTickParam->pAiControl->dwAiParam[0];
        if (@CM@)
        {
            pAiTickParam->pAiControl->dwAiParam[0] = 0;
            AITACTICS_UseSkill(pGame, pUnit, 4, 284, pTarget, 0, 0);
            return;
        }
    }
    else
    {
        pAiTickParam->pAiControl->dwAiParam[0] = 0;
    }
    if (nDistance > PARAM(2))
    {
@RM@
    }
    if (nDistance > PARAM(0))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
lStall:
    IDLE(25);
''',extra='''int sub_000000014037A5F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0
''' if 0 else '',needs='unitxy room gamef',axes=dict(CM=['pAiTickParam->pAiControl->dwAiParam[0] > PARAM(1)','PARAM(1) < pAiTickParam->pAiControl->dwAiParam[0]'],AW=['''if (!pTarget)
        goto lStall;
    const int bStanding = UNITS_IsStanding(pTarget);
    D2AiControlStrc*& pAiControl = pAiTickParam->pAiControl;
    if (bStanding)''','''if (!pTarget)
    {
        IDLE(25);
        return;
    }
    if ((pTarget->dwUnitType == 0 || pTarget->dwUnitType == 1) && pTarget->mode == 1)''','''if (!pTarget)
    {
        IDLE(25);
        return;
    }
    if (UNITS_IsStanding(pTarget))''','''if (pTarget && UNITS_IsStanding(pTarget))''','''if (!pTarget)
        goto lStall;
    if (UNITS_IsStanding(pTarget))'''],ST0=['int'],RM=['''        const int nY = CLIENTS_GetUnitY(pTarget);
        const int nX = CLIENTS_GetUnitX(pTarget);
        if (sub_000000014037A5F0(pGame, pUnit, UNITS_GetRoom(pTarget), nX, nY, 0, 0))
            goto lStall;''','''        const int nY = CLIENTS_GetUnitY(pTarget);
        const int nX = CLIENTS_GetUnitX(pTarget);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        if (sub_000000014037A5F0(pGame, pUnit, pRoom, nX, nY, 0, 0))
            goto lStall;''','''        if (sub_000000014037A5F0(pGame, pUnit, UNITS_GetRoom(pTarget), CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget), 0, 0))
            goto lStall;''','''        if (AITACTICS_TeleportTo(pGame, pUnit, pTarget))
            goto lStall;''','''        if (AITACTICS_Teleport(pGame, pUnit, UNITS_GetRoom(pTarget), CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)))
            goto lStall;'''],IS=['''    const int nMode = pUnit->mode;
    if (pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1)
        return nMode == 1;
    return 0;''','''    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
        return pUnit->mode == 1;
    default:
        return 0;
    }''','''    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return nMode == 1;
    case 1:
        return nMode == 1;
    }
    return 0;''','''    const int nMode = pUnit->mode;
    if (pUnit->dwUnitType == 0)
        return nMode == 1;
    if (pUnit->dwUnitType == 1)
        return nMode == 1;
    return 0;''','''    int bStanding = 0;
    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        bStanding = nMode == 1;
        break;
    case 1:
        bStanding = nMode == 1;
        break;
    }
    return bStanding;''','''    const int nMode = pUnit->mode;
    int bStanding = 0;
    if (pUnit->dwUnitType == 0)
        bStanding = nMode == 1;
    else if (pUnit->dwUnitType == 1)
        bStanding = nMode == 1;
    return bStanding;''','''    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return nMode == 1 ? 1 : 0;
    case 1:
        return nMode == 1 ? 1 : 0;
    default:
        return 0;
    }''','''    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return nMode == 1;
    case 1:
        return nMode == 1;
    }
    return 0;''','''    if (!pUnit)
        return 0;
    int bStanding = 0;
    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        bStanding = nMode == 1;
        break;
    case 1:
        bStanding = nMode == 1;
        break;
    }
    return bStanding;''','''    if (!pUnit)
        return 0;
    const int nMode = pUnit->mode;
    int bStanding = 0;
    if (pUnit->dwUnitType == 0)
        bStanding = nMode == 1;
    else if (pUnit->dwUnitType == 1)
        bStanding = nMode == 1;
    return bStanding;''','''    if (!pUnit)
        return 0;
    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return nMode == 1 ? 1 : 0;
    case 1:
        return nMode == 1 ? 1 : 0;
    default:
        return 0;
    }''','''    if (!pUnit)
        return 0;
    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return nMode == 1;
    case 1:
        return nMode == 1;
    }
    return 0;''','''    const int nType = pUnit->dwUnitType;
    const int nMode = pUnit->mode;
    if (nType != 0 && nType != 1)
        return 0;
    return nMode == 1;''']),PRE=('''inline int AITACTICS_Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    return sub_000000014037A5F0(pGame, pUnit, pRoom, nX, nY, 0, 0);
}
inline int AITACTICS_TeleportTo(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return AITACTICS_Teleport(pGame, pUnit, UNITS_GetRoom(pTarget), nX, nY);
}
inline @ST0@ UNITS_IsStanding(D2UnitStrc* pUnit)
{
@IS@
}
''',))
F('1404A2CA0','Calls one of the guards of a prime evil and marks it as its own.',[''],'''
    @AR@
    @GO@
    if (pGuard)
    {
        pGuard->dwFlags |= 0x4000000;
        EnableState(pGuard, 184);
    }
''',extra='''void* sub_0000000140430680(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode, int nRings, short nFlags);   // 0x0000000140430680
inline D2UnitStrc* const& FirstUnit(D2UnitStrc* const& pFirst, D2UnitStrc* const& pSecond)
{
    return pFirst ? pFirst : pSecond;
}
inline short PickMonster(const short (&aList)[8], const unsigned int& nIndex)
{
    return aList[nIndex];
}
inline int PickMode(const int (&aList)[8], const unsigned int& nIndex)
{
    return aList[nIndex];
}
inline D2UnitStrc* SpawnGuard(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pSource, int nMonster, int nMode)
{
    return (D2UnitStrc*)sub_0000000140430680(pGame, pSource ? pSource : pUnit, nMonster, nMode, 4, 0);
}
inline D2UnitStrc* SpawnGuard2(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pSource, int nMonster, int nMode)
{
    if (!pSource)
        pSource = pUnit;
    return (D2UnitStrc*)sub_0000000140430680(pGame, pSource, nMonster, nMode, 4, 0);
}
inline D2UnitStrc* SpawnGuard3(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode)
{
    return (D2UnitStrc*)sub_0000000140430680(pGame, pUnit, nMonster, nMode, 4, 0);
}
''',needs='states tables assert',PRE=(H_BITS,H_ENABLE0,H_ENABLE),sig='void sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pSource)',axes=dict(ORD=[''],AR=['const int nModes[8] = {8, 8, 8, 8, 8, 8, 8, 8};\n    const short nMonsters[8] = {725, 725, 726, 726, 727, 728, 729, 730};','const short nMonsters[8] = {725, 725, 726, 726, 727, 728, 729, 730};\n    const int nModes[8] = {8, 8, 8, 8, 8, 8, 8, 8};'],GO=['const unsigned int nIndex = AI_RollUnitSeed(pUnit) & 7;\n    D2UnitStrc* pGuard = (D2UnitStrc*)sub_0000000140430680(pGame, FirstUnit(pSource, pUnit), nMonsters[nIndex], nModes[nIndex], 4, 0);', 'const unsigned int nIndex = AI_RollUnitSeed(pUnit) & 7;\n    D2UnitStrc* pGuard = (D2UnitStrc*)sub_0000000140430680(pGame, pSource ? pSource : pUnit, nMonsters[nIndex], nModes[nIndex], 4, 0);', 'const unsigned int nIndex = AI_RollUnitSeed(pUnit) & 7;\n    D2UnitStrc* pGuard = SpawnGuard3(pGame, FirstUnit(pSource, pUnit), nMonsters[nIndex], nModes[nIndex]);', 'const unsigned int nIndex = AI_RollUnitSeed(pUnit) & 7;\n    D2UnitStrc* pGuard = (D2UnitStrc*)sub_0000000140430680(pGame, FirstUnit(pSource, pUnit), PickMonster(nMonsters, nIndex), PickMode(nModes, nIndex), 4, 0);', 'const unsigned int nIndex = AI_RollUnitSeed(pUnit) & 7;\n    D2UnitStrc* pGuard = (D2UnitStrc*)sub_0000000140430680(pGame, pSource ? pSource : pUnit, PickMonster(nMonsters, nIndex), PickMode(nModes, nIndex), 4, 0);', 'const unsigned int nIndex = AI_RollUnitSeed(pUnit) & 7;\n    D2UnitStrc* pGuard = SpawnGuard3(pGame, FirstUnit(pSource, pUnit), PickMonster(nMonsters, nIndex), PickMode(nModes, nIndex));', 'D2UnitStrc* const& pOwner = pUnit;\n    const unsigned int nRoll = AI_RollUnitSeed(pOwner) & 7;\n    const unsigned int& nIndex = nRoll;\n    D2UnitStrc* pGuard = (D2UnitStrc*)sub_0000000140430680(pGame, pSource ? pSource : pOwner, nMonsters[nIndex], nModes[nIndex], 4, 0);', 'const unsigned int nRoll = AI_RollUnitSeed(pUnit) & 7;\n    const unsigned int& nIndex = nRoll;\n    D2UnitStrc* pGuard = (D2UnitStrc*)sub_0000000140430680(pGame, FirstUnit(pSource, pUnit), nMonsters[nIndex], nModes[nIndex], 4, 0);']))
