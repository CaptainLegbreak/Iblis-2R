struct D2GameStrc;
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    D2CoordStrc tGameCoords;                // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                            // 0x000
    char unk0x004[0x38 - 0x4];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;
    };
    char unk0x040[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
};

struct ModeChange
{
    int mode;                               // 0x00
    int value;                              // 0x04
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    unsigned char state;                    // 0x20
    unsigned char field21;                  // 0x21
    unsigned short field22;                 // 0x22
    unsigned int field24;                   // 0x24
    unsigned long long field28;             // 0x28
};

void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, ModeChange* pState);   // 0x00000001403E5120
// iblis: differs canonical SlotState same 48-byte object, the scalar ModeChange view of it
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pState, int nFlag);   // 0x00000001403E4A40

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct Data_140488590
{
    char unk0x00[0x48];
    int nState;                             // 0x48
};

// Switches the unit's mode once: the first time it moves it ten tiles back along x (mode 4) and marks the data done;
// later calls flag the unit and reset it to mode 0 in place.
// 0x0000000140488590
void sub_0000000140488590(D2GameStrc* pGame, D2UnitStrc* pUnit, Data_140488590** ppData)
{
    Data_140488590* pData = *ppData;
    ModeChange tChange;
    if (pData->nState == 1)
    {
        if (pUnit)
            pUnit->dwFlagEx |= 0x20000;
        sub_00000001403E5120(pUnit, 0, &tChange);
        tChange.x = 0;
        tChange.y = 0;
        sub_00000001403E4A40(pGame, &tChange, 1);
        return;
    }
    int nY = UNITS_GetYPosition(pUnit);
    int nX = UNITS_GetXPosition(pUnit);
    sub_00000001403E5120(pUnit, 4, &tChange);
    tChange.x = nX - 10;
    tChange.y = nY;
    sub_00000001403E4A40(pGame, &tChange, 1);
    pData->nState = 1;
}
