import sys; sys.path.insert(0,'/home/claude/s')
_c49=sys.argv; sys.argv=['f48.py','NONE']
exec(open('/home/claude/s/f/f48.py').read())
sys.argv=_c49; W=sys.argv[1:]
WISP='''struct D2UnitFindArgStrc
{
    int nFlags;                             // 0x00
    int n04;                                // 0x04
    long long n08;                          // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    long long n18;                          // 0x18
    int nX;                                 // 0x20
    int nY;                                 // 0x24
    int nSize;                              // 0x28
    int n2C;                                // 0x2C
    long long n30, n38, n40, n48, n50;      // 0x30
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct HeapAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct D2UnitArrayStrc
{
    D2UnitStrc** pData;                     // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10
@AC@    ~D2UnitArrayStrc()
    {
        if (nCapacity >= 0)
            reinterpret_cast<HeapAllocator*>(sub_0000000140BB4BD0())->Free(pData);
    }
    D2UnitStrc** begin() { return pData; }
    D2UnitStrc** end() { return pData + nCount; }
};
struct D2UnitFindDataStrc
{
    D2UnitArrayStrc tUnits;                 // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x18
    int (*pfnCallback)(D2UnitStrc* pUnit, D2UnitFindArgStrc* pArg);   // 0x20
    D2UnitFindArgStrc* pArg;                // 0x28
    int n30;                                // 0x30
    int nX;                                 // 0x34
    int nY;                                 // 0x38
    int nSize;                              // 0x3C
@FD@};
void sub_00000001402DFEC0(unsigned char nVersion, D2UnitFindDataStrc* pFindData);   // 0x00000001402DFEC0
// iblis: differs the queued search under the type name this unit uses
int sub_000000014049BAE0(D2UnitStrc* pUnit, D2UnitFindArgStrc* pArg);   // 0x000000014049BAE0
struct StatList;
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
void sub_000000014042D560(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014042D560
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
@IS@ void AIGENERAL_SetAiControlParam(D2UnitStrc* pUnit, int nParam, int nValue)
{
@SP@}
inline void STATLIST_SetListExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = (float)nExpireFrame;
}
inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    }
    return (pUnit->secondaryFlags & 0x4000000) != 0;
}
'''
if W and W[0]=='14049BB90':
    Q['statlist']='''struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x24 - 0x20];
    float fDelay;                           // 0x24
};
'''
    aip.O.insert(aip.O.index('unit')+1,'statlist')
def _find(n,p): return '''            if (tFind.tUnits.nCount == %d)
            {
                int nIndex = 0;
                for (D2UnitStrc* pFound : tFind.tUnits)
                {
                    AIGENERAL_SetAiControlParam(pFound, 1, %d);
                    AIGENERAL_SetAiControlParam(pFound, 2, 0);
                    AIGENERAL_SetAiControlParam(pFound, 3, ++nIndex);
                    IDLE_(pFound, 337 - pGame->frame %% 337);
                }
                IDLE(337 - pGame->frame %% 337);
                return;
            }
'''.replace('IDLE_(','sub_000000014042C5B0(pGame, ')%(n,p)
F('14049BB90','AITHINK_Fn025_Willowisp: joins others of its kind to a figure around the player and shoots from it; alone it fades, strikes, shoots and drifts.',['CTAMKN','CTAKMN','CTAMNK','CTANMK'],'''
    int nApproachOffsets[7][4][2] =
    {
        { { -10, -3 }, { 1, -5 }, { 6, 0 }, { 4, 10 } },
        { { -9, -2 }, { -6, -11 }, { -2, -5 }, { 6, 1 } },
        { { 0, 13 }, { -12, 0 }, { 7, 5 }, { -3, -11 } },
        { { -15, -3 }, { -6, -3 }, { -4, -5 }, { -6, -13 } },
        { { -12, -2 }, { -6, 2 }, { -5, 5 }, { 1, 11 } },
        { { -13, -6 }, { -8, -11 }, { -7, 0 }, { 1, 8 } },
        { { -5, -8 }, { -8, 1 }, { 1, -6 }, { 6, 9 } },
    };
    int nCastOffsets[7][4][2] =
    {
        { { 1, -5 }, { 6, 0 }, { 4, 10 }, { -10, -3 } },
        { { 1, 8 }, { -9, -2 }, { -5, 4 }, { 1, 8 } },
        { { -12, 0 }, { 7, 5 }, { -3, -11 }, { 11, -2 } },
        { { 7, 9 }, { -15, -3 }, { -6, -13 }, { 9, 7 } },
        { { -5, -7 }, { -5, -7 }, { 9, 0 }, { -12, -2 } },
        { { -8, -11 }, { -2, -6 }, { -2, -6 }, { -13, -6 } },
        { { -8, 1 }, { 1, -6 }, { 6, 9 }, { 0, 0 } },
    };
    int nCircleApproachOffsets[5][2] = { { -5, -5 }, { 3, -5 }, { 6, 3 }, { 3, 6 }, { -5, 3 } };
    int nCircleCastOffsets[5][2] = { { 6, 3 }, { 3, 6 }, { -5, 3 }, { -5, -5 }, { 3, -5 } };
    if (pTarget && pGame->frame > pAiControl->dwAiParam[2] && sub_0000000140413030(pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)) < 1024 && pAiControl->dwAiParam[0] < 4 && @RK@ <= nDifficulty + 2)
        pAiControl->dwAiParam[0] = 4;
    if (pAiControl->dwAiParam[0] == 4)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        const int nX = CLIENTS_GetUnitX(pUnit);
        const int nY = CLIENTS_GetUnitY(pUnit);
        D2UnitFindArgStrc tFindArg = {};
        tFindArg.nFlags = 0x583;
        tFindArg.nX = nX;
        tFindArg.nY = nY;
        tFindArg.nSize = 32;
        @FI2@
        tFind.pRoom = pRoom;
        tFind.pfnCallback = sub_000000014049BAE0;
        tFind.pArg = &tFindArg;
        tFind.n30 = 0;
        tFind.nX = nX;
        tFind.nY = nY;
        tFind.nSize = 32;
        sub_00000001402DFEC0(pGame->nVersion, &tFind);
'''+(_find(4,6)+_find(5,5)).replace('\n    ','\n').replace('            if (tFind','        if (tFind',1)+'''        pAiControl->dwAiParam[0] = 2;
        IDLE(8);
        return;
    }
    if (pAiControl->dwAiParam[0] >= 6)
    {
        if (pAiControl->dwAiParam[2] > 4)
        {
            pAiControl->dwAiParam[0] = 2;
            IDLE(8);
            return;
        }
        const int nX = CLIENTS_GetUnitX(pTarget) + nApproachOffsets[pAiControl->dwAiParam[0] - 6][pAiControl->dwAiParam[2] - 1][0];
        const int nY = CLIENTS_GetUnitY(pTarget) + nApproachOffsets[pAiControl->dwAiParam[0] - 6][pAiControl->dwAiParam[2] - 1][1];
        if (sub_0000000140413400(pUnit, nX, nY) > 3)
        {
            if (@CG@ < 34)
                sub_000000014042CEE0(pGame, pUnit, 4);
            else
                sub_000000014042D560(pGame, pUnit, nX, nY);
            return;
        }
        if (pGame->frame % 67)
        {
            IDLE(67 - pGame->frame % 67);
            return;
        }
        if (pAiControl->dwAiParam[1] < 3)
        {
            if (!nCastOffsets[pAiControl->dwAiParam[0] - 6][pAiControl->dwAiParam[2] - 1][0] && !nCastOffsets[pAiControl->dwAiParam[0] - 6][pAiControl->dwAiParam[2] - 1][1])
            {
                ++pAiControl->dwAiParam[1];
                IDLE(67 - pGame->frame % 67);
                return;
            }
            const int nCastX = CLIENTS_GetUnitX(pTarget) + nCastOffsets[pAiControl->dwAiParam[0] - 6][pAiControl->dwAiParam[2] - 1][0];
            const int nCastY = CLIENTS_GetUnitY(pTarget) + nCastOffsets[pAiControl->dwAiParam[0] - 6][pAiControl->dwAiParam[2] - 1][1];
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 7, nCastX, nCastY);
            ++pAiControl->dwAiParam[1];
            return;
        }
        ++pAiControl->dwAiParam[0];
        pAiControl->dwAiParam[1] = 0;
        if (pAiControl->dwAiParam[0] - 6 > 6)
        {
            pAiControl->dwAiParam[0] = 2;
            pAiControl->dwAiParam[2] = pGame->frame + 1800;
        }
        IDLE(337 - pGame->frame % 337);
@UD@        if (pTarget && @UT@ == 0 && !SUNIT_IsDead(pTarget))
        {
            const int nExpireFrame = pGame->frame + 1728000;
            D2StatListStrc* pStatList = AllocState(2, nExpireFrame, @UT@, pTarget->dwUnitId);
            if (pStatList)
            {
                STATLIST_SetStatValue(pGame->nVersion, (StatList*)pStatList, 80, 50 * (nDifficulty + 1), 0);
                STATLIST_SetListExpireFrame(pStatList, nExpireFrame);
                EVENT_SetEvent((Game*)pGame, (Unit*)pTarget, 12, nExpireFrame, 0, 0, 0);
                Merge(pTarget, pStatList, 1);
            }
        }
        return;
    }
    if (pAiControl->dwAiParam[0] == 5)
    {
        if (pAiControl->dwAiParam[2] > 5)
        {
            pAiControl->dwAiParam[0] = 2;
            IDLE(8);
            return;
        }
        const int nX = CLIENTS_GetUnitX(pTarget) + nCircleApproachOffsets[pAiControl->dwAiParam[2] - 1][0];
        const int nY = CLIENTS_GetUnitY(pTarget) + nCircleApproachOffsets[pAiControl->dwAiParam[2] - 1][1];
        if (sub_0000000140413400(pUnit, nX, nY) > 3)
        {
            if (@CHF@ < 34)
                sub_000000014042CEE0(pGame, pUnit, 4);
            else
                sub_000000014042D560(pGame, pUnit, nX, nY);
            return;
        }
        if (pGame->frame % 67)
        {
            IDLE(67 - pGame->frame % 67);
            return;
        }
        if (pAiControl->dwAiParam[1] < 3)
        {
            if (!nCircleCastOffsets[pAiControl->dwAiParam[2] - 1][0] && !nCircleCastOffsets[pAiControl->dwAiParam[2] - 1][1])
            {
                ++pAiControl->dwAiParam[1];
                IDLE(337 - pGame->frame % 337);
                return;
            }
            const int nCastX = CLIENTS_GetUnitX(pTarget) + nCircleCastOffsets[pAiControl->dwAiParam[2] - 1][0];
            const int nCastY = CLIENTS_GetUnitY(pTarget) + nCircleCastOffsets[pAiControl->dwAiParam[2] - 1][1];
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 7, nCastX, nCastY);
            ++pAiControl->dwAiParam[1];
            return;
        }
        pAiControl->dwAiParam[0] = 2;
        pAiControl->dwAiParam[2] = pGame->frame + 1800;
        IDLE(337 - pGame->frame % 337);
        return;
    }
    if (pAiControl->dwAiParam[0] == 1)
    {
        if (pAiControl->dwAiParam[1] <= 0)
        {
            if (bCombat)
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, nullptr);
                pAiControl->dwAiParam[0] = 3;
                return;
            }
            if (CH(0))
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, nullptr);
                pAiControl->dwAiParam[0] = 2;
                return;
            }
        }
        --pAiControl->dwAiParam[1];
        if (CH(2))
        {
            pAiControl->dwAiParam[0] = 1;
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
            return;
        }
        pAiControl->dwAiParam[0] = 1;
        sub_000000014042CEE0(pGame, pUnit, 6);
        return;
    }
    if (!bCombat && (pAiControl->dwAiParam[0] == 2 || @CC@ < PARAM(0)))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 7, pTarget);
        pAiControl->dwAiParam[0] = 0;
        return;
    }
    if (bCombat && (pAiControl->dwAiParam[0] == 3 || @CC@ < PARAM(1)))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        pAiControl->dwAiParam[0] = 0;
        return;
    }
    if (@CE@ < PARAM(2))
    {
        pAiControl->dwAiParam[0] = 1;
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        pAiControl->dwAiParam[1] = 3;
        return;
    }
    pAiControl->dwAiParam[0] = 1;
    sub_000000014042CEE0(pGame, pUnit, 4);
    pAiControl->dwAiParam[1] = 3;
''',okx=lambda c:c['UT']==c['UD'],extra=WISP,axes=dict(CG=['AI_RollPercentage(pUnit)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','(int)(AI_RollSeed(&pUnit->pSeed) % 100)'],CE=['AI_RollPercentage(pUnit)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','(int)(AI_RollSeed(&pUnit->pSeed) % 100)'],CC=['AI_RollPercentage(pUnit)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','(int)(AI_RollSeed(&pUnit->pSeed) % 100)'],UT=['pTarget->dwUnitType','nUnitType'],UD=['','        const int nUnitType = pTarget->dwUnitType;\n'],IS=['inline','__forceinline'],RK=['(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 1000)','(int)(AI_RollSeed(&pUnit->pSeed) % 1000)'],
 AC=['    D2UnitArrayStrc() {}\n','    D2UnitArrayStrc() : pData(nullptr), nCount(0) {}\n','    D2UnitArrayStrc() : pData(nullptr), nCount(0), nCapacity(0) {}\n'],FI2=['D2UnitFindDataStrc tFind;','D2UnitFindDataStrc tFind = {};','D2UnitFindDataStrc tFind{};'],FD=['','    D2UnitFindDataStrc()\n    {\n        tUnits.nCapacity = 0;\n        pRoom = nullptr;\n        pfnCallback = nullptr;\n        pArg = nullptr;\n        n30 = 0;\n        nX = 0;\n        nY = 0;\n        nSize = 0;\n        tUnits.pData = nullptr;\n        tUnits.nCount = 0;\n    }\n','    D2UnitFindDataStrc() : pRoom(nullptr), pfnCallback(nullptr), pArg(nullptr), n30(0), nX(0), nY(0), nSize(0) {}\n'],
 SP=['    if (!pUnit || pUnit->dwUnitType != 1)\n        return;\n    if (pUnit->pMonsterData)\n    {\n        if (pUnit->pMonsterData->pAiControl)\n            pUnit->pMonsterData->pAiControl->dwAiParam[nParam - 1] = nValue;\n    }\n','    D2AiControlStrc* pAiControl = nullptr;\n    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)\n        pAiControl = pUnit->pMonsterData->pAiControl;\n    if (pAiControl)\n        pAiControl->dwAiParam[nParam - 1] = nValue;\n','    if (!pUnit)\n        return;\n    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData && pUnit->pMonsterData->pAiControl)\n        pUnit->pMonsterData->pAiControl->dwAiParam[nParam - 1] = nValue;\n','    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl)\n        return;\n    pUnit->pMonsterData->pAiControl->dwAiParam[nParam - 1] = nValue;\n','    if (!pUnit || pUnit->dwUnitType != 1)\n        return;\n    D2AiControlStrc* pAiControl = pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;\n    if (pAiControl)\n        pAiControl->dwAiParam[nParam - 1] = nValue;\n']),needs='statlist attack attackxy idle walkf room event unitxy game',limit=800)
