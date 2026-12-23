import sys; sys.path.insert(0,'/home/claude/s')
_c45=sys.argv; sys.argv=['f44.py','NONE']
exec(open('/home/claude/s/f/f44.py').read())
sys.argv=_c45; W=sys.argv[1:]
for _k in ('unit','mode','hit'): Q[_k]=Q[_k].replace('dwMode','mode')
if W and W[0]=='140495930':
    Q['game']=Q['game'].replace('    int frame;                              // 0x170\n','    int frame;                              // 0x170\n    char unk0x174[0x2230 - 0x174];\n'+LISTS)
    if 'struct D2UnitStrc;' not in Q['game']: Q['game']='struct D2UnitStrc;\n'+Q['game']
    if 'pListNext' not in Q['unit']: Q['unit']=Q['unit'].replace('    char unk0x150[0x1BD - 0x150];','    char unk0x150[0x158 - 0x150];\n    struct D2UnitStrc* pListNext;           // 0x158\n    char unk0x160[0x1BD - 0x160];')
    Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xB2 - 0x90];\n    unsigned short nSoundId;                // 0xB2\n    char unk0xB4[0xB8 - 0xB4];\n    struct D2UnitStrc* pSoundSync;          // 0xB8\n    char unk0xC0[0x100 - 0xC0];')
    Q['room']='''struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppAdjacentRooms;     // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x58 - 0x44];
    int nLastDeadGUIDs[4];                  // 0x58
};
'''+Q['room'].replace('struct D2ActiveRoomStrc;\n','')
FALLEN=GETU+'''inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
inline void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, unsigned int* pNumRooms)
{
    *pppRoomList = pRoom->ppAdjacentRooms;
    *pNumRooms = pRoom->nNumRooms;
}
inline int* DUNGEON_GetLastDeadGUIDs(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->nLastDeadGUIDs;
}
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pSyncUnit)
{
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundSync = pSyncUnit;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlags |= 0x400;
}
int sub_0000000140413360(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413360
struct AiCommandParams
{
    int nParams[6];
};
AiCommand* sub_0000000140339860(D2GameStrc* pUnused, D2UnitStrc* pUnit);   // 0x0000000140339860
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline void AIGENERAL_CopyAiCommand(D2GameStrc* pGame, D2UnitStrc* pUnit, AiCommand* pCommand)
{
    AiCommand* pCopy = sub_0000000140339860(pGame, pUnit);
    *(AiCommandParams*)&pCopy->nCommand = *(AiCommandParams*)&pCommand->nCommand;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (pAiControl)
        pAiControl->pCommands = pCopy;
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline int AITACTICS_WalkToTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
'''
_L=dict(K=aip.LOC['K'])
F('140495930','AITHINK_Fn006_Fallen: runs from the fresh corpses of its kind; otherwise shouts its band to the attack, follows such an order, strikes, or closes in.',['AK','KA'],'''
    const int nMode = pUnit->mode;
    if (nMode == 0 || nMode == 12)
        return;
    D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;
    const int nX = CLIENTS_GetUnitX(pUnit);
    const int nY = CLIENTS_GetUnitY(pUnit);
    D2ActiveRoomStrc** ppRoomList;
    unsigned int nNumRooms;
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nNumRooms);
    for (; nNumRooms; ++ppRoomList, --nNumRooms)
    {
        int* pDeadGUID = DUNGEON_GetLastDeadGUIDs(*ppRoomList);
        for (int i = 0; i < 4; ++i, ++pDeadGUID)
        {
            D2UnitStrc* pCorpse = SUNIT_GetServerUnit(pGame, 1, *pDeadGUID);
            if (pCorpse && pCorpse->mode == 0 && (unsigned int)sub_0000000140413360(pCorpse, nX, nY) < 15)
            {
                pAiControl->dwAiParam[0] = 1;
                sub_0000000140339930(pGame, pUnit);
                AITACTICS_SetAiParam(pUnit, 0, 50, 0);
                if (AITACTICS_WalkAwayFromTarget(pGame, pUnit, pAiTickParam->pTarget, 12, 1))
                {
                    if (@R20@ < 1)
                        SUNIT_AttachSound(pUnit, 18, nullptr);
                    return;
                }
                nNumRooms = 1;
                break;
            }
        }
    }
    if (nMode != 1)
    {
        IDLE(10);
        return;
    }
@LL@
    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    if (!pCommand)
    {
        if (!bCombat && AIUTIL_IsGettingHit(pUnit))
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
            return;
        }
        if (nDistance < 15 && AIGENERAL_GetMinionOwner(pUnit) == pUnit && CH(0))
        {
            {
                AiCommand tCommand;
                tCommand.nCommand = 1;
                sub_00000001403399D0(pGame, pUnit, &tCommand);
                AIGENERAL_CopyAiCommand(pGame, pUnit, &tCommand);
            }
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, pTarget);
            return;
        }
        if (bCombat)
        {
            if (!pAiControl->dwAiParam[0])
            {
                if (!(CH(2)))
                {
                    if (@CHF@ < 30)
                    {
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, pTarget);
                        return;
                    }
                    IDLE(10);
                    return;
                }
            }
            pAiControl->dwAiParam[0] = 0;
            if (CH(3))
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                return;
            }
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        if (nDistance > PARAM(1))
        {
            if (@CHF@ < 30)
            {
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 3);
                return;
            }
            IDLE(10);
            return;
        }
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (pCommand->nCommand == 1)
    {
        if (bCombat)
        {
            if (CH(2))
            {
                if (CH(3))
                {
                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    return;
                }
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
                return;
            }
            IDLE(5);
            return;
        }
        if (!AITACTICS_WalkToTargetUnit(pGame, pUnit, pTarget, 0))
            sub_0000000140339930(pGame, pUnit);
        return;
    }
    sub_0000000140339930(pGame, pUnit);
    IDLE(10);
''',extra=CMD+FALLEN,axes=dict(R20=['(int)(AI_RollUnitSeed(pUnit) % 20)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 20)'],LL=[''.join(aip.LOC[c] for c in o) for o in('DCTMN','DCTNM')],**CMDX),needs='attack hit idle walk walkf walkclose walkaway freecmd cmdset command server room event unitxy aiparam game',limit=800)
MIMP='''struct Record_14006CAE0;
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
void sub_000000014042D9E0(D2UnitStrc* pUnit, int nRange, int nSkillId, int nSkillMode);   // 0x000000014042D9E0
__forceinline int MONSTERS_ValidateId(unsigned char nVersion, int nMonsterId)
{
@VI@
}
__forceinline D2MonStatsTxt* MONSTERMODE_GetMonStatsTxtRecord(unsigned char nVersion, int nMonsterId)
{
    return (D2MonStatsTxt*)sub_000000014006CAE0(nVersion, MONSTERS_ValidateId(nVersion, nMonsterId));
}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
@SX@
}
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
__forceinline void AITHINK_DropMount(D2UnitStrc* pUnit, D2MonStatsTxt* pTowerRecord, int nDifficulty)
{
    sub_000000014042D9E0(pUnit, pTowerRecord->wAiParam[1][nDifficulty], pTowerRecord->nSkill[0], (signed char)pTowerRecord->nSkillMode[0]);
    AIGENERAL_GetAiControlFromUnit(pUnit)->dwAiParam[0] = -1;
}
'''
if W and W[0]=='1404AE780':
    Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xE8 - 0x90];\n    int nOwnerType;                         // 0xE8\n    int nOwnerId;                           // 0xEC\n    char unk0xF0[0x100 - 0xF0];')
F('1404AE780','AITHINK_SpecialState16_MountedImp: from its tower shoots or lobs what the tower carries; without a living tower it goes back to its own ways.',['DTAKN','DTANK','DATKN','TDAKN'],'''
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pUnit);
    if (STATES_CheckState(pUnit, 143) && pOwner)
    {
        D2MonStatsTxt* pTowerRecord = MONSTERMODE_GetMonStatsTxtRecord(pGame->nVersion, 492);
        D2MonStatsTxt* pImpRecord = MONSTERMODE_GetMonStatsTxtRecord(pGame->nVersion, 493);
@BB@        if (nDistance < pImpRecord->wAiParam[1][nDifficulty] && @CHF@ < pImpRecord->wAiParam[2][nDifficulty])
        {
            const int nSkillIndex = pAiTickParam->pAiControl->dwAiParam[1];
            if (pAiTickParam->pAiControl->dwAiParam[2])
            {
                SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * pImpRecord->wAiParam[3][nDifficulty]);
                SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * pImpRecord->wAiParam[3][nDifficulty]);
            }
            if (pTowerRecord->nSkill[nSkillIndex] >= 0)
            {
                AITACTICS_UseSkill(pGame, pUnit, pTowerRecord->nSkillMode[nSkillIndex], pTowerRecord->nSkill[nSkillIndex], pTarget, 0, 0);
                return;
            }
        }
        else if (@CHF@ < 50)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
            return;
        }
        IDLE(20);
        return;
    }
    sub_0000000140441530(pGame, pUnit, AIGENERAL_GetAiControlFromUnit(pUnit), 0);
    IDLE(1);
''',extra=MIMP,PRE=(H_STATE,),axes=dict(BB=['        if (nDistance > 24 || SUNIT_IsDead(pOwner) || STATLIST_GetUnitAlignment(pOwner) || !pAiControl->dwAiParam[1])\n        {\n            sub_000000014042D9E0(pUnit, pTowerRecord->wAiParam[1][nDifficulty], pTowerRecord->nSkill[0], (signed char)pTowerRecord->nSkillMode[0]);\n            AIGENERAL_GetAiControlFromUnit(pUnit)->dwAiParam[0] = -1;\n            return;\n        }\n', '        if (nDistance > 24 || SUNIT_IsDead(pOwner) || STATLIST_GetUnitAlignment(pOwner))\n        {\n            sub_000000014042D9E0(pUnit, pTowerRecord->wAiParam[1][nDifficulty], pTowerRecord->nSkill[0], (signed char)pTowerRecord->nSkillMode[0]);\n            AIGENERAL_GetAiControlFromUnit(pUnit)->dwAiParam[0] = -1;\n            return;\n        }\n        if (!pAiControl->dwAiParam[1])\n        {\n            sub_000000014042D9E0(pUnit, pTowerRecord->wAiParam[1][nDifficulty], pTowerRecord->nSkill[0], (signed char)pTowerRecord->nSkillMode[0]);\n            AIGENERAL_GetAiControlFromUnit(pUnit)->dwAiParam[0] = -1;\n            return;\n        }\n', '        if (nDistance > 24 || SUNIT_IsDead(pOwner) || STATLIST_GetUnitAlignment(pOwner))\n        {\n            AITHINK_DropMount(pUnit, pTowerRecord, nDifficulty);\n            return;\n        }\n        if (!pAiControl->dwAiParam[1])\n        {\n            AITHINK_DropMount(pUnit, pTowerRecord, nDifficulty);\n            return;\n        }\n'],ND2=[''],VI=['    return nMonsterId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount ? -1 : nMonsterId;','    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;\n    return nRecords <= nMonsterId ? -1 : nMonsterId;'],SX=['    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    switch (pUnit->dwUnitType)\n    {\n    case 0:\n        return pUnit->mode == 0 || pUnit->mode == 17;\n    case 1:\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    }\n    return pUnit->secondaryFlags & 0x4000000;', '    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    switch (pUnit->dwUnitType)\n    {\n    case 0:\n        return pUnit->mode == 0 || pUnit->mode == 17;\n    case 1:\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    }\n    return (pUnit->secondaryFlags & 0x4000000) != 0;', '    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    switch (pUnit->dwUnitType)\n    {\n    case 0:\n        return pUnit->mode == 0 || pUnit->mode == 17;\n    case 1:\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    }\n    return 0;', '    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    if (pUnit->dwUnitType == 0)\n    {\n        if (pUnit->mode == 0 || pUnit->mode == 17)\n            return 1;\n    }\n    else if (pUnit->dwUnitType == 1)\n    {\n        if (pUnit->mode == 0 || pUnit->mode == 12)\n            return 1;\n    }\n    else if (pUnit->secondaryFlags & 0x4000000)\n        return 1;\n    return 0;', '    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    switch (pUnit->dwUnitType)\n    {\n    case 0:\n        if (pUnit->mode == 0 || pUnit->mode == 17)\n            return 1;\n        break;\n    case 1:\n        if (pUnit->mode == 0 || pUnit->mode == 12)\n            return 1;\n        break;\n    default:\n        if (pUnit->secondaryFlags & 0x4000000)\n            return 1;\n        break;\n    }\n    return 0;', '    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    switch (pUnit->dwUnitType)\n    {\n    default:\n        return pUnit->secondaryFlags & 0x4000000;\n    case 0:\n        return pUnit->mode == 0 || pUnit->mode == 17;\n    case 1:\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    }', '    if (pUnit->dwFlags & 0x10000)\n        return 1;\n    switch (pUnit->dwUnitType)\n    {\n    case 0:\n        return pUnit->mode == 0 || pUnit->mode == 17;\n    case 1:\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    default:\n        return pUnit->secondaryFlags & 0x4000000;\n    }', '    if (pUnit->dwFlags & 0x10000)\n        return true;\n    if (pUnit->dwUnitType == 0)\n        return pUnit->mode == 0 || pUnit->mode == 17;\n    if (pUnit->dwUnitType == 1)\n        return pUnit->mode == 0 || pUnit->mode == 12;\n    return (pUnit->secondaryFlags & 0x4000000) != 0;']),needs='aistate attack useskill server states tables game',limit=800)
MAXH='''#define AI_MAX(a, b) ((a) > (b) ? (a) : (b))
inline int AI_Max(int a, int b)
{
    return a > b ? a : b;
}
inline const int& AI_MaxRef(const int& a, const int& b)
{
    return a < b ? b : a;
}
'''
SR='''void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
int sub_0000000140496170();   // 0x0000000140496170
// iblis: differs only its address is taken here
'''
if W and W[0]=='140496260':
    Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x8A];\n    unsigned char nAIdel[3];                // 0x8A\n    char unk0x8D[0x90 - 0x8D];\n    short wAiParam')
    if 'nAIdel' not in Q['mon']: print(Q['mon'][:500])
F('140496260','AITHINK_Fn008_SandRaider: charges its blade by turns and strikes with it; when hurt runs to its own; otherwise strikes, circles and closes in.',['DCTAMNK','DCTANMK','DCTANKM','DCTAKNM'],'''
    if (!pAiControl->dwAiParam[0])
    {
        sub_000000014029D1C0(pUnit, 90, 0);
        sub_000000014029D1C0(pUnit, 91, 0);
        pAiControl->dwAiParam[1] = 0;
    }
    ++pAiControl->dwAiParam[0];
    if (pAiControl->dwAiParam[0] == PARAM(4))
    {
@OV@        IDLE(pMonStatsTxt->nAIdel[nDifficulty] + 1);
        return;
    }
    if (pAiControl->dwAiParam[0] > PARAM(4))
    {
@EN@        pAiControl->dwAiParam[1] = 1;
    }
    if (pAiControl->dwAiParam[2] < 7 && sub_0000000140281450(pUnit) < PARAM(0))
    {
        D2AiFindArgsStrc tArgs;
        tArgs.pResult = nullptr;
        tArgs.nDistance = 0x7FFFFFFF;
        sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_0000000140496170, 1);
        if (tArgs.pResult)
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 0);
            return;
        }
        ++pAiControl->dwAiParam[2];
    }
    if (nDistance > 4 && !pAiControl->dwAiParam[1] && CH(1))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 0, 0);
        return;
    }
    if (bCombat)
    {
        if (pAiControl->dwAiParam[1] == 1 && pMonStatsTxt->nSkill[0] >= 0)
        {
            '''+US(0,0,'pTarget',0)+'''
            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
            return;
        }
        if (CH(2))
        {
            if (CH(6))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else if (pAiControl->dwAiParam[1] || CH(3))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
@WA@    {
        pAiControl->dwAiParam[0] = 0;
        pAiControl->dwAiParam[1] = 0;
    }
    IDLE(15);
''',extra=ARGS+MAXH+SR,axes={'OV': ['        switch (PARAM(5))\n        {\n        default:\n            UNITS_SetOverlay(pUnit, 46);\n            break;\n        case 1:\n            UNITS_SetOverlay(pUnit, 150);\n            break;\n        }\n', '        UNITS_SetOverlay(pUnit, PARAM(5) == 1 ? 150 : 46);\n', '        if (PARAM(5) == 1)\n            UNITS_SetOverlay(pUnit, 150);\n        else\n            UNITS_SetOverlay(pUnit, 46);\n', '        int nOverlay = 46;\n        if (PARAM(5) == 1)\n            nOverlay = 150;\n        UNITS_SetOverlay(pUnit, nOverlay);\n', '        switch (PARAM(5))\n        {\n        case 1:\n            UNITS_SetOverlay(pUnit, 150);\n            break;\n        default:\n            UNITS_SetOverlay(pUnit, 46);\n            break;\n        }\n'], 'WA': ['    int nWait = 24 - PARAM(4);\n    if (nWait < 6)\n        nWait = 6;\n    if (pAiControl->dwAiParam[0] > PARAM(4) + nWait)\n', '    if (pAiControl->dwAiParam[0] > PARAM(4) + AI_Max(24 - PARAM(4), 6))\n', '    if (pAiControl->dwAiParam[0] > PARAM(4) + AI_MaxRef(24 - PARAM(4), 6))\n', '    const int nWait = AI_Max(24 - PARAM(4), 6) + PARAM(4);\n    if (pAiControl->dwAiParam[0] > nWait)\n', '    if (pAiControl->dwAiParam[0] > PARAM(4) + AI_MAX(24 - PARAM(4), 6))\n', '    if (pAiControl->dwAiParam[0] > PARAM(4) + AI_Max(6, 24 - PARAM(4)))\n', '    const int nCharge = PARAM(4);\n    int nWait = 24 - nCharge;\n    if (nWait < 6)\n        nWait = 6;\n    if (pAiControl->dwAiParam[0] > nCharge + nWait)\n'], 'EN': ['        switch (PARAM(5))\n        {\n        default:\n            EnableState(pUnit, 91);\n            break;\n        case 1:\n            EnableState(pUnit, 90);\n            break;\n        }\n', '        if (PARAM(5) == 1)\n            EnableState(pUnit, 90);\n        else\n            EnableState(pUnit, 91);\n', '        switch (PARAM(5))\n        {\n        case 1:\n            EnableState(pUnit, 90);\n            break;\n        default:\n            EnableState(pUnit, 91);\n            break;\n        }\n']},PRE=(H_ENABLE0,H_STATE[:H_STATE.index('__forceinline int STATES_CheckState')],H_ENABLE),needs='life findcb attack walkf useskill states tables game',limit=800)
