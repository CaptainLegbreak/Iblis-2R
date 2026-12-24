import sys; sys.path.insert(0,'/home/claude/s')
_c48=sys.argv; sys.argv=['f47.py','NONE']
exec(open('/home/claude/s/f/f47.py').read())
sys.argv=_c48; W=sys.argv[1:]
if W and W[0]=='14049ABC0':
    if 'cachedType' not in Q['unit']:
        assert '    char unk0x150[0x1BD - 0x150];' in Q['unit']
        Q['unit']=Q['unit'].replace('    char unk0x150[0x1BD - 0x150];','    char unk0x150[0x178 - 0x150];\n    int cachedType;                         // 0x178\n    int cachedKind;                         // 0x17C\n    int width;                              // 0x180\n    int height;                             // 0x184\n    char unk0x188[0x1BD - 0x188];')
SIZES='''int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
@IZ@ int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
    return pUnit->width;
}
'''
_col='''D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pSource, int nSize, unsigned int nMask, unsigned int nOtherMask, int nStep, int nMaxDistance, int bAdjacent);   // 0x00000001402ACDB0
// iblis: differs the room and the point under the type names this unit uses
'''
F('14049ABC0','AITHINK_Fn023_Vulture: flies off when nothing is near, circles above, comes down to a corpse or a target close by, and strikes.',['CTAMKN','CTAMNK','CTAKMN','TCAMKN'],'''
    int nState = pAiControl->dwAiParam[0];
    if (!pTarget)
    {
@Z1@    }
    const int bFar = sub_0000000140413030(pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)) > 144;
    if (pTarget)
    {
        if (UNITS_GetRoom(pTarget) != UNITS_GetRoom(pUnit) && bFar)
        {
            if (nState >= 1)
            {
                if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
                {
                    sub_000000014042D620(pGame, pUnit, pUnit, 9, 2, 3);
                    AITACTICS_Idle(pGame, pUnit, 12);
                    pAiControl->dwAiParam[0] = -1;
                    return;
                }
            }
            else
            {
                sub_000000014042D620(pGame, pUnit, pTarget, 2, 9, 0);
                return;
            }
        }
    }
    if (!nState && !AIGENERAL_GetMinionOwner(pUnit) && pTarget && bFar && @CHF@ < 60)
    {
        sub_000000014049A5E0(pGame, pUnit);
        pAiControl->dwAiParam[0] = SEED_RollMasked(&pUnit->pSeed, 8) + 24;
        sub_000000014042D620(pGame, pUnit, pTarget, 8, 8, 8);
        AITACTICS_Idle(pGame, pUnit, 12);
        return;
    }
    D2AiFindArgsStrc tArgs;
@AG@    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_000000014049AA80, 1);
    if (nState > 1)
    {
        if (tArgs.pResult || ((unsigned int)pAiTickParam->nTargetDistance < 6 && @CHF@ < 15))
        {
            pAiControl->dwAiParam[0] = 1;
            nState = 1;
            goto RestoreTarget;
        }
        sub_000000014049A5E0(pGame, pUnit);
        const int nX = CLIENTS_GetUnitX(pUnit);
        const int nY = CLIENTS_GetUnitY(pUnit);
        if (pAiControl->dwAiParam[1] && pAiControl->dwAiParam[2] && sub_0000000140413400(pUnit, pAiControl->dwAiParam[1], pAiControl->dwAiParam[2]) > 1)
        {
            D2CoordStrc tCoord;
            tCoord.nX = pAiControl->dwAiParam[1];
            tCoord.nY = pAiControl->dwAiParam[2];
@FC@
            --pAiControl->dwAiParam[0];
            AITACTICS_SetAiParam(pUnit, 7, 0, 0);
            sub_000000014042D4A0(pGame, pUnit, pAiControl->dwAiParam[1], pAiControl->dwAiParam[2]);
            AITACTICS_Idle(pGame, pUnit, 12);
            return;
        }
        const int nRadius = nState + 8;
@MV@
        int nThreshold = @T2@;
@TH@
        while ((int)sub_0000000140413400(pUnit, nMoveX, nMoveY) < nThreshold)
        {
            if (nMoveX < nX)
                --nMoveX;
            else if (nMoveX > nX)
                ++nMoveX;
            if (nMoveY < nY)
                --nMoveY;
            else if (nMoveY > nY)
                ++nMoveY;
            if (nMoveX == nX && nMoveY == nY)
            {
                ++nMoveX;
                ++nMoveY;
            }
        }
        pAiControl->dwAiParam[1] = nMoveX;
        pAiControl->dwAiParam[2] = nMoveY;
        AITACTICS_SetAiParam(pUnit, 7, 0, 0);
        sub_000000014042D4A0(pGame, pUnit, nMoveX, nMoveY);
        AITACTICS_Idle(pGame, pUnit, 12);
        --pAiControl->dwAiParam[0];
        return;
    }
    else if (nState >= 1)
    {
    RestoreTarget:
        if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
        {
            sub_000000014042D620(pGame, pUnit, pTarget, 9, 2, 3);
            AITACTICS_Idle(pGame, pUnit, 12);
            pAiControl->dwAiParam[0] = -1;
            return;
        }
        pAiControl->dwAiParam[0] = 8;
        AITACTICS_Idle(pGame, pUnit, 12);
    }
    if (bCombat)
    {
        if (CH(0))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(1));
        return;
    }
    if (nState != -1 && !(CH(4)))
    {
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(1));
        return;
    }
    if (CH(3))
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 0);
    else
        sub_000000014042D620(pGame, pUnit, pTarget, 2, 9, 0);
    pAiControl->dwAiParam[0] = 0;
    AITACTICS_Idle(pGame, pUnit, 12);
''',extra=ARGS+MAXH+'''#define AI_MIN(a, b) ((a) < (b) ? (a) : (b))
inline int AI_Min(int a, int b)
{
    return a < b ? a : b;
}
inline const int& AI_MinRef(const int& a, const int& b)
{
    return b < a ? b : a;
}
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
int sub_000000014049AA80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x000000014049AA80
void sub_000000014049A5E0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A5E0
int AITHINK_TryRestoreGroundCollision(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A820
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
void sub_000000014042D4A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014042D4A0
'''+_col+SIZES+'''__forceinline int COLLISION_GetFreeCoordinates(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, unsigned int nMask, int bAdjacent)
{
    return FreeCoordinatesImpl(pRoom, pCoord, nullptr, nSize, nMask, nMask, 1, 50, bAdjacent) != nullptr;
}
__forceinline int SEED_RollMasked(D2SeedStrc* pSeed, unsigned int nMax)
{
    return AI_RollSeed(pSeed) & (nMax - 1);
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
'''+EVD,axes=dict(IF=['__forceinline'],IZ=['__forceinline'],Z1=['''        if (nState < 1)
        {
            AITACTICS_Idle(pGame, pUnit, 12);
            return;
        }
        if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
        {
            sub_000000014042D620(pGame, pUnit, pUnit, 9, 2, 3);
            AITACTICS_Idle(pGame, pUnit, 12);
            pAiControl->dwAiParam[0] = -1;
            return;
        }
''','''        if (nState >= 1)
        {
            if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
            {
                sub_000000014042D620(pGame, pUnit, pUnit, 9, 2, 3);
                AITACTICS_Idle(pGame, pUnit, 12);
                pAiControl->dwAiParam[0] = -1;
                return;
            }
        }
        else
        {
            AITACTICS_Idle(pGame, pUnit, 12);
            return;
        }
'''],
 AG=['    tArgs.pResult = nullptr;\n    tArgs.nDistance = 121;\n    tArgs.nLifePercent = PARAM(2);\n','    tArgs.nDistance = 121;\n    tArgs.pResult = nullptr;\n    tArgs.nLifePercent = PARAM(2);\n'],
 FC=['''            if (pTarget && COLLISION_GetFreeCoordinates(UNITS_GetRoom(pTarget), &tCoord, UNITS_GetUnitSizeX(pUnit), 0xFFFF, 1))
            {
                pAiControl->dwAiParam[1] = tCoord.nX;
                pAiControl->dwAiParam[2] = tCoord.nY;
            }
            else if (COLLISION_GetFreeCoordinates(UNITS_GetRoom(pUnit), &tCoord, UNITS_GetUnitSizeX(pUnit), 0xFFFF, 1))
            {
                pAiControl->dwAiParam[1] = tCoord.nX;
                pAiControl->dwAiParam[2] = tCoord.nY;
            }''','''            if (pTarget && COLLISION_GetFreeCoordinates(UNITS_GetRoom(pTarget), &tCoord, UNITS_GetUnitSizeX(pUnit), 0xFFFF, 1) || COLLISION_GetFreeCoordinates(UNITS_GetRoom(pUnit), &tCoord, UNITS_GetUnitSizeX(pUnit), 0xFFFF, 1))
            {
                pAiControl->dwAiParam[1] = tCoord.nX;
                pAiControl->dwAiParam[2] = tCoord.nY;
            }'''],
 T2=['2 * nRadius','2 * (nState + 8)','2 * nState + 16','nRadius << 1'],MV=['''        int nMoveX = CLIENTS_GetUnitX(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * (nState + 8));\n        int nMoveY = CLIENTS_GetUnitY(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * (nState + 8));''','''        int nMoveX = CLIENTS_GetUnitX(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nState + 16);\n        int nMoveY = CLIENTS_GetUnitY(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nState + 16);''','''        int nMoveX = CLIENTS_GetUnitX(pTarget) - (nState + 8) + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);\n        int nMoveY = CLIENTS_GetUnitY(pTarget) - (nState + 8) + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);''','''        const int nSpan = 2 * nRadius;
        int nMoveX = CLIENTS_GetUnitX(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, nSpan);
        int nMoveY = CLIENTS_GetUnitY(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, nSpan);''','''        int nMoveX = CLIENTS_GetUnitX(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);
        int nMoveY = CLIENTS_GetUnitY(pTarget) - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);''','''        const int nTargetX = CLIENTS_GetUnitX(pTarget);
        int nMoveX = nTargetX - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);
        const int nTargetY = CLIENTS_GetUnitY(pTarget);
        int nMoveY = nTargetY - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);''','''        int nMoveX = CLIENTS_GetUnitX(pTarget) + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius) - nRadius;
        int nMoveY = CLIENTS_GetUnitY(pTarget) + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius) - nRadius;''','''        const int nTargetX = CLIENTS_GetUnitX(pTarget);
        int nMoveX = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius) - nRadius + nTargetX;
        const int nTargetY = CLIENTS_GetUnitY(pTarget);
        int nMoveY = SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius) - nRadius + nTargetY;'''],
 TH=['        nThreshold = nThreshold < 12 ? 12 : nThreshold;\n        nThreshold = nThreshold > 36 ? 36 : nThreshold;','        nThreshold = AI_Max(nThreshold, 12);\n        if (nThreshold > 36)\n            nThreshold = 36;','        nThreshold = AI_Min(AI_Max(nThreshold, 12), 36);','        nThreshold = AI_MinRef(AI_MaxRef(nThreshold, 12), 36);','        nThreshold = AI_MIN(AI_MAX(nThreshold, 12), 36);','''        if (nThreshold < 12)
            nThreshold = 12;
        else if (nThreshold > 36)
            nThreshold = 36;''','''        if (nThreshold < 12)
            nThreshold = 12;
        if (nThreshold > 36)
            nThreshold = 36;''','''        nThreshold = nThreshold < 12 ? 12 : nThreshold > 36 ? 36 : nThreshold;''']),needs='attack walk wait2 randpath aiparam findcb room escape event server unitxy game',limit=800)
A2=ARGS.replace('    char unk0x10[0x18 - 0x10];\n','    D2UnitStrc* pThird;                     // 0x10\n').replace('    char unk0x3C[0x68 - 0x3C];','    char unk0x3C[0x40 - 0x3C];\n    int n40;                                // 0x40\n    char unk0x44[0x68 - 0x44];')
F('1404A2210','AITHINK_Fn050_Mephisto_GetTarget: looks for a weaker or a nearer target and takes it by chance, else keeps the one it has.',['A'],'''
    D2AiFindArgsStrc tArgs = {};
@AG@    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404A2060, 1);
    @K1@pThird = tArgs.pThird;
    if (pThird && CH(1))
        return pThird;
    @K1@pSecond = tArgs.pSecond;
    if (pSecond && CH(2))
        return pSecond;
    return pTarget;
''',sig='D2UnitStrc* sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxt, D2UnitStrc* pTarget, unsigned char nDifficulty)',extra=A2+'int sub_00000001404A2060(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x00000001404A2060\n// iblis: differs the search's arguments under the name every caller of the search uses\n',axes=dict(K1=['D2UnitStrc* '],AG=['    tArgs.nDistance = 0x7FFFFFFF;\n    tArgs.nSecondDistance = 0x7FFFFFFF;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0x7FFFFFFF;\n    tArgs.n40 = 0;\n','    tArgs.nLife = 0x7FFFFFFF;\n    tArgs.nDistance = 0x7FFFFFFF;\n    tArgs.nSecondDistance = 0x7FFFFFFF;\n']),needs='findcb game',limit=800)
