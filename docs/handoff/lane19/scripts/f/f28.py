import sys; sys.path.insert(0,'/home/claude/s')
_c28=sys.argv; sys.argv=['f27.py','NONE']
exec(open('/home/claude/s/f/f27.py').read())
sys.argv=_c28; W=sys.argv[1:]
H_BITS=aip.H_STATE[:aip.H_STATE.index('__forceinline int STATES_CheckState')]
QT0=Q['tables']; 
if W and W[0]=='140498540':
    Q['tables']=Q['tables'].replace('__force','').replace('inline D2DataTablesStrc* DATATBLS','__forceinline D2DataTablesStrc* DATATBLS')
    F('140498540','AITHINK_Fn016_ClawViper: claws in combat; leaps at a target in reach, glowing until it lands, and otherwise closes in.',['DCTAMN','DCTMAN','DCTANM'],'''
    if (pAiTickParam->pAiControl->dwAiParam[0])
    {
@OFF@
    }
    if (bCombat)
    {
        if (CH(2))
        {
            if (CH(3))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        IDLE(PARAM(4));
        return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < PARAM(1) && CH(0)
        && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], pTarget, @XY@))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
@ON@
        pAiTickParam->pAiControl->dwAiParam[0] = 1;
        return;
    }
    if (@CHF@ < 50)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(4));
''',extra='void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0\n',PRE=(H_BITS,H_ENABLE0,H_ENABLE),needs='states tables useskill attack walkf place unitxy',limit=1200,axes=dict(XY=['CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)'],
OFF=['''        switch (PARAM(5))
        {
        case 0:
            break;
        case 2:
            sub_000000014029D1C0(pUnit, 91, 0);
            break;
        default:
            sub_000000014029D1C0(pUnit, 90, 0);
            break;
        }''','''        const short nColor = PARAM(5);
        if (nColor)
        {
            if (nColor == 2)
                sub_000000014029D1C0(pUnit, 91, 0);
            else
                sub_000000014029D1C0(pUnit, 90, 0);
        }''','''        const short nColor = PARAM(5);
        if (nColor)
            sub_000000014029D1C0(pUnit, nColor == 2 ? 91 : 90, 0);'''],
ON=['''        switch (PARAM(5))
        {
        case 0:
            break;
        case 2:
            EnableState(pUnit, 91);
            break;
        default:
            EnableState(pUnit, 90);
            break;
        }''','''        const short nGlow = PARAM(5);
        if (nGlow)
        {
            if (nGlow == 2)
                EnableState(pUnit, 91);
            else
                EnableState(pUnit, 90);
        }''']))
    Q['tables']=QT0
ZQ='''@VI@ int MONSTERS_GetRunVelocity(D2MonStatsTxt* pMonStatsTxt)
{
@VL@}
bool sub_0000000140297EA0(D2UnitStrc* pUnit);   // 0x0000000140297EA0
// iblis: differs the unit under the type name this unit uses
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the game, the player and the quest flags under the type names this unit uses
inline int QUESTRECORD_IsDone(D2BitBufferStrc* pQuestFlags, int nQuest)
{
    D2_ASSERT(pQuestFlags);
    return pQuestFlags->pBuffer[2 * nQuest] & 1;
}
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
inline int COLLISION_CheckMask(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    return sub_00000001402AB0A0(pRoom, nX, nY, nMask);
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline void AIGENERAL_GetOwnerData(D2UnitStrc* pUnit, int* pOwnerGUID, int* pOwnerType)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (!pAiControl->pGame)
    {
        *pOwnerGUID = -1;
        return;
    }
    *pOwnerGUID = pAiControl->dwOwnerGUIDEx;
    *pOwnerType = pAiControl->dwOwnerTypeEx;
}
@FI@ int AITACTICS_RunAwayFromTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nMaxDistance > 5)
        AITACTICS_SetAiParam(pUnit, 0, 0, nMaxDistance);
    const short nFlags = bDeleteEvent ? 4 : 0;
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_000000014042CC10(pGame, pUnit, nX, nY, nMaxDistance, 1, nFlags);
}
'''
VL=['''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        nVelocity = nExcess > 0 ? nExcess : 0;
        if (nVelocity >= 120)
            nVelocity = 120;
    }
    return nVelocity;
''','''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        const int nPositive = nExcess > 0 ? nExcess : 0;
        nVelocity = nPositive < 120 ? nPositive : 120;
    }
    return nVelocity;
''','''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        nVelocity = nExcess > 0 ? nExcess : 0;
        nVelocity = nVelocity >= 120 ? 120 : nVelocity;
    }
    return nVelocity;
''']
if W and W[0]=='1404A1110':
    Q['room']=Q['room'].replace('struct D2ActiveRoomStrc;\n','''struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2ActiveRoomDataStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2ActiveRoomDataStrc* data;             // 0x18
};
''')
    if 'nVelocity' not in Q['mon']: Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x68];\n    short nVelocity;                        // 0x68\n    short nRun;                             // 0x6A\n    char unk0x6C[0x90 - 0x6C];\n    short wAiParam')
    F('1404A1110','AITHINK_Fn048_ZakarumZealot: flees a player who has cleansed its temple; strikes, circles, and runs off once when badly hurt.',['CTAMKN','CTAKMN','CTANMK','CTMANK','CTANKM'],'''
    const int nVelocity = MONSTERS_GetRunVelocity(pMonStatsTxt);
    const int nLifePercentage = sub_0000000140281450(pUnit);
    if (!sub_0000000140297EA0(pUnit))
    {
        D2UnitStrc* pPlayer = pTarget;
        if (pTarget)
        {
            if (pTarget->dwUnitType == 1)
            {
                int nOwnerGUID;
                int nOwnerType;
                AIGENERAL_GetOwnerData(pTarget, &nOwnerGUID, &nOwnerType);
                if (nOwnerType == 0)
                    pPlayer = sub_00000001403772D0(pGame, 0, nOwnerGUID);
            }
            if (pPlayer && pPlayer->dwUnitType == 0 && DATATBLS_GetActFromLevel(pGame->nVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit))) == 2
                && QUESTRECORD_IsDone(sub_000000014030DF30(pGame, pPlayer), 21))
            {
                AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
                if (!AITACTICS_RunAwayFromTarget(pGame, pUnit, pTarget, 8, 1))
                    AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
                return;
            }
        }
    }
    if (AIUTIL_IsGettingHit(pUnit))
    {
        if (!pAiControl->dwAiParam[1] && nLifePercentage < PARAM(2))
        {
            pAiControl->dwAiParam[0] = 0;
            AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
            if (AITACTICS_RunAwayFromTarget(pGame, pUnit, pTarget, 8, 1))
                return;
            pAiControl->dwAiParam[1] = 5;
        }
        const int nY = CLIENTS_GetUnitY(pUnit);
        const int nX = CLIENTS_GetUnitX(pUnit);
        @RM@
        {
            if (bCombat)
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            else
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            return;
        }
    }
    if (pAiControl->dwAiParam[1])
        --pAiControl->dwAiParam[1];
    if (bCombat)
    {
        if (pAiControl->dwAiParam[0] && @CHF@ >= PARAM(0))
        {
            pAiControl->dwAiParam[0] = 0;
            if (@CHF@ < 80)
                IDLE(10);
            else
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        pAiControl->dwAiParam[0] = 1;
        if (CH(1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    pAiControl->dwAiParam[0] = 0;
    if (CH(3))
    {
        AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
        AITACTICS_RunToTargetUnit(pGame, pUnit, pTarget);
        return;
    }
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
''',extra=ZQ,axes=dict(RM=['D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);\n        if (sub_00000001402AB0A0(pRoom, nX, nY, 0x40))','if (COLLISION_CheckMask(UNITS_GetRoom(pUnit), nX, nY, 0x40))'],VL=VL,VI=['inline','__forceinline']),needs='life room server walkaway hit walkclose attack walkf walkfn unitxy',limit=1200)
