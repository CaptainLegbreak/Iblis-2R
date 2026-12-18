// 0x00000001405905E0  D2Game\src\Objects\ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction51_JungleStash (1.14d 0x00583F10). D2R returns 0 for a used stash,
// drops the targetable flag and the collision release, and reads the player id through the asserting getter.
struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;                        // +0x9C
    char _unk0xA0[0x98];
    int dwParm1;                                     // +0x138
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
char sub_000000014034AD40(D2UnitStrc* pUnit);   // 0x000000014034AD40
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_0000000140510E50(D2UnitStrc* pObject, int nUnitId);   // 0x0000000140510E50
void sub_0000000140594630(D2ObjOperateFnStrc* pOp, unsigned char nTrap);   // 0x0000000140594630

// 0x00000001405905E0
int sub_00000001405905E0(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const D2ObjectsTxt* pRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + (pRecord->dwFrameCnt1 >> 8), 0, 0, 0);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 10, pOp->pGame->dwGameFrame + 1 + pRecord->dwParm1, 0, 0, 0);
    sub_0000000140594630(pOp, sub_000000014034AD40(pOp->hObject) & 0x7F);
#line 2597 "D2Game\\src\\Objects\\ObjMode.cpp"
    sub_0000000140510E50(pOp->hObject, UNITS_GetUnitId(pOp->hPlayer, __FILE__, __LINE__));
    return 1;
}
