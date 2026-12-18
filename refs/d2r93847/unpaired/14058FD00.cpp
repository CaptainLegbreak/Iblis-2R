// 0x000000014058FD00  D2Game\src\Objects\ObjMode.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction22_Well (1.14d 0x005858A0). D2R returns 0 unless the well is in
// mode 0 or 1, reads and writes the charge byte through accessors, picks the mode from the charges left (empty: 2,
// half: 1) and returns whether the well had charges.
struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjectsTxt
{
    char _unk0x00[0x134];
    int dwParm0;                                     // +0x134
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
const D2ObjectsTxt* sub_000000014034AD90(D2UnitStrc* pObject);   // 0x000000014034AD90
char sub_000000014034AD40(D2UnitStrc* pUnit);   // 0x000000014034AD40
unsigned char sub_0000000140510E40(const D2ObjectsTxt* pObjectsTxtRecord);   // 0x0000000140510E40
int sub_00000001405949A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const D2ObjectsTxt* pObjectsTxtRecord);   // 0x00000001405949A0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void sub_000000014034E9D0(D2UnitStrc* pObject, unsigned char nLevel);   // 0x000000014034E9D0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x000000014058FD00
int sub_000000014058FD00(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0 && UNITS_GetUnitMode(pOp->hObject) != 1)
    {
        return 0;
    }

    const D2ObjectsTxt* pObjectsTxtRecord = sub_000000014034AD90(pOp->hObject);
    unsigned char nCharges = sub_000000014034AD40(pOp->hObject);
    const int nHalf = sub_0000000140510E40(pObjectsTxtRecord) / 2;
    if (nCharges && sub_00000001405949A0(pOp->pGame, pOp->hPlayer, pObjectsTxtRecord))
    {
        --nCharges;
        if (nCharges == 0)
        {
            UNITS_ChangeAnimMode(pOp->hObject, 2);
        }
        else if (nCharges == nHalf)
        {
            UNITS_ChangeAnimMode(pOp->hObject, 1);
        }

        sub_000000014034E9D0(pOp->hObject, nCharges);
        EVENT_SetEvent(pOp->pGame, pOp->hObject, 2, pOp->pGame->dwGameFrame + 1 + pObjectsTxtRecord->dwParm0, 0, 0, 0);
        return 1;
    }

    return nCharges != 0;
}
