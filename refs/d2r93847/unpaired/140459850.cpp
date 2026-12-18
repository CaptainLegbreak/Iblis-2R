// 0x0000000140459850  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo18_TowerChestSpawner (1.14d, Source/D2Game/MISSILES/MissMode.cpp) and D2MOO
// (MIT): the Countess's chest plays its sound on the first frame, opens on the frame its range sets, and then keeps
// dropping gold on free spots around itself every few frames. D2R evaluates the range through the missile formula and
// takes the gold's level from the area at the game's settings.
struct D2SeedStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x21];
    unsigned short wGameFlags;                       // +0x128
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int dwParam[3];                                  // +0x5C
    char _unk0x68[0x54];
    unsigned int nRangeCalc;                         // +0xBC
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2ItemGenStrc
{
    D2UnitStrc* pOwner;                              // +0x00
    D2SeedStrc* pSeed;                               // +0x08
    D2GameStrc* pGame;                               // +0x10
    int nItemLevel;                                  // +0x18
    int nUnk1C;                                      // +0x1C
    unsigned int nItemId;                            // +0x20
    int nQuality;                                    // +0x24
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
    D2ActiveRoomStrc* pRoom;                         // +0x30
    unsigned short wUnk38;                           // +0x38
    unsigned short wGameFlags;                       // +0x3A
    int nUnk3C;                                      // +0x3C
    int nUnk40;                                      // +0x40
    char _unk0x44[0x84];
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nMissileId);   // 0x0000000140166040
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x00000001403B4A90
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
void OBJMODE_OpenTowerChest(D2ObjOperateFnStrc* pOp);   // 0x0000000140592CF0
void sub_00000001403BDAA0(D2UnitStrc* pMissile, unsigned char nValue);   // 0x00000001403BDAA0
unsigned char sub_00000001403BC2F0(D2UnitStrc* pMissile);   // 0x00000001403BC2F0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* sub_000000014043DE10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pReturnCoords, unsigned char nArg);   // 0x000000014043DE10
// iblis: differs it returns the room holding the free spot (used as a room below)
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int sub_0000000140508F80(D2GameStrc* pGame, int nLevelId, unsigned char nDifficulty, int bExpansion);   // 0x0000000140508F80
int DATATBLS_GetItemIndexFromCode(unsigned int nDataSet, unsigned int nCode);   // 0x0000000140313EF0
D2UnitStrc* sub_000000014043CD50(D2GameStrc* pGame, D2ItemGenStrc* pItemGen, int bApplyExplicit);   // 0x000000014043CD50
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140459850
int MISSMODE_SrvDo18_TowerChestSpawner(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2169 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxt = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxt)
    {
        return 2;
    }

    const int nCurrentFrame = MISSILE_GetFramesLeft(pMissile);
    if (nCurrentFrame == 1)
    {
        D2UnitStrc* pObject = SUNIT_GetServerUnit(pGame, 2, sub_00000001403BC0A0(pMissile));
        if (pObject)
        {
            SUNIT_AttachSound(pObject, 99, nullptr);
        }
    }

    const int nLevel = sub_00000001403BB470(pMissile);
#line 2188 "D2Game\\src\\Missiles\\MissMode.cpp"
    const int nMissileId = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
    const unsigned int nRangeCalc = pMissilesTxt->nRangeCalc;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nDataSet, pMissile, pOwner, nRangeCalc, nMissileId, nLevel);
    if (nCurrentFrame == nRange - pMissilesTxt->dwParam[0])
    {
        const int nObjectGUID = sub_00000001403BC0A0(pMissile);
        D2ObjOperateFnStrc op;
        op.pGame = pGame;
        op.hPlayer = nullptr;
        D2UnitStrc* pObject = SUNIT_GetServerUnit(pGame, 2, nObjectGUID);
        if (pObject)
        {
            op.hObject = pObject;
            op.pSeed = UNITS_GetSeed(pObject);
#line 2200 "D2Game\\src\\Missiles\\MissMode.cpp"
            op.nObjectIdx = UNITS_GetUnitClassId(pObject, __FILE__, __LINE__);
            OBJMODE_OpenTowerChest(&op);
        }

        sub_00000001403BDAA0(pMissile, 1);
    }

    if (sub_00000001403BC2F0(pMissile))
    {
        int nFrequency = 4 * pMissilesTxt->dwParam[1];
        if (nFrequency < 1)
        {
            nFrequency = 1;
        }

        if (!(nCurrentFrame % nFrequency))
        {
            D2CoordStrc coords;
            UNITS_GetCoords(pMissile, &coords);
            const int nRange = pMissilesTxt->dwParam[2];
            D2SeedStrc* pSeed = UNITS_GetSeed(pMissile);
            coords.nX += SEED_RollLimitedRandomNumber(pSeed, 2 * nRange + 1) - nRange;
            coords.nY += SEED_RollLimitedRandomNumber(pSeed, 2 * nRange + 1) - nRange;
            D2CoordStrc returnCoords;
            D2ActiveRoomStrc* pRoom = sub_000000014043DE10(pGame, UNITS_GetRoom(pMissile), &coords, &returnCoords, 1);
            if (pRoom)
            {
                const int bExpansion = pGame->nDataSet != 1;
                const unsigned char nDifficulty = pGame->nDifficulty;
                const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
                const int nItemLevel = sub_0000000140508F80(pGame, nLevelId, nDifficulty, bExpansion);
                D2ItemGenStrc drop = {};
                drop.pOwner = pMissile;
                drop.pSeed = nullptr;
                drop.pGame = pGame;
                drop.wGameFlags = pGame->wGameFlags;
                drop.nItemId = DATATBLS_GetItemIndexFromCode(pGame->nDataSet, 0x20646C67);
                drop.nQuality = 3;
                drop.nX = returnCoords.nX;
                drop.nY = returnCoords.nY;
                drop.pRoom = pRoom;
                drop.wUnk38 = 1;
                drop.nUnk40 = 2;
                drop.nItemLevel = nItemLevel;
                sub_000000014043CD50(pGame, &drop, 0);
            }
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
