// 0x00000001405904D0  D2Game\src\Objects\ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction48_TrappedSoul (1.14d 0x005869F0). D2R returns 1 when the soul
// drops or starts operating, and reads the class id through the asserting getter.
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
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
D2UnitStrc* sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0
// iblis: differs the trapped soul tests the dropped item (rax) the function returns
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860

// 0x00000001405904D0
int sub_00000001405904D0(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    if ((unsigned int)SEED_RollLimitedRandomNumber(pOp->pSeed, 100) < 90)
    {
        if (!sub_00000001405930B0(pOp, 0))
        {
            return 0;
        }

        UNITS_ChangeAnimMode(pOp->hObject, 5);
        return 1;
    }

#line 3288 "D2Game\\src\\Objects\\ObjMode.cpp"
    const int nClassId = UNITS_GetUnitClassId(pOp->hObject, __FILE__, __LINE__);
    const D2ObjectsTxt* pRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, nClassId);
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + (pRecord->dwFrameCnt1 >> 8), 0, 0, 0);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 9, pOp->pGame->dwGameFrame + 20, 0, 0, 0);
    return 1;
}
