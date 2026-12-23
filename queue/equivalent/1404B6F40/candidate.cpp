// The helpers defined inline have no call here: the link inlined them.

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc;

struct AiCommand
{
    char unk0x00[0x14];
    int x;                                  // 0x14
    int y;                                  // 0x18
    int nArg1;                              // 0x1C
    int nArg2;                              // 0x20
};
struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned long long unk0x20;             // 0x20
    unsigned long long unk0x28;             // 0x28
};
AiCommand* sub_0000000140339B40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCommand);   // 0x0000000140339B40
int sub_0000000140428490(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140428490
int sub_000000014038BB20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014038BB20
void sub_0000000140428500(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140428500
void sub_000000014038BB80(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014038BB80
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg3);   // 0x00000001403E4A40
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// Sends a freed quest character away once: remembers where it goes, opens its portal and has it cast.
// 0x00000001404B6F40
int sub_00000001404B6F40(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    AiCommand* pCommand = sub_0000000140339B40(pGame, pUnit, 3);
    if (!pCommand || pCommand->x || pCommand->y)
        return 0;
    pCommand->x = UNITS_GetXPosition(pUnit) + 3;
    pCommand->y = UNITS_GetYPosition(pUnit) + 3;
    const int nClassId = pUnit->dwClassId;
    int (*pfnIsDone)(D2GameStrc*, D2UnitStrc*) = nClassId != 527 ? sub_0000000140428490 : sub_000000014038BB20;
    if (!pfnIsDone(pGame, pUnit))
    {
        void (*pfnOpenPortal)(D2GameStrc*, D2UnitStrc*) = nClassId != 527 ? sub_0000000140428500 : sub_000000014038BB80;
        pfnOpenPortal(pGame, pUnit);
        sub_0000000140254410(pUnit, 6, 0, 0);
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        ModeChange tChange;
        sub_00000001403E5120(pUnit, 12, &tChange);
        tChange.nX = nX;
        tChange.nY = nY;
        sub_00000001403E4A40(pGame, &tChange, 1);
    }
    pCommand->nArg1 = 1;
    pCommand->nArg2 = 0;
    sub_000000014042C5B0(pGame, pUnit, 1);
    return 1;
}
