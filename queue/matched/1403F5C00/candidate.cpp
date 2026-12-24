struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    char pad0x10[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char pad0x40[0x1BD - 0x40];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1400670E0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
    char unk0x34[0x1FC - 0x34];
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int sub_00000001403BAC50(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BAC50

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// The monster's base class, or -1 for anything else.
inline int GetBaseId(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MONSTER)
        return -1;
    int nId = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->tableIndex, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;
}

struct Search_1403F5C00
{
    D2UnitStrc* pTarget;                    // 0x00
    char unk0x08[0x10];
    int nDistance;                          // 0x18
};

// Search callback: keeps the nearest living monster of the unit's own base class.
// 0x00000001403F5C00
int sub_00000001403F5C00(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, Search_1403F5C00* pSearch)
{
    if (!pTarget || pTarget->dwUnitType != UNIT_MONSTER || pUnit == pTarget)
        return 0;
    if (GetBaseId(pUnit) != GetBaseId(pTarget))
        return 0;
    if (pTarget->dwUnitType == UNIT_MONSTER && (pTarget->mode == 0 || pTarget->mode == 12))
        return 0;
    int nY = UNITS_GetYPosition(pTarget);
    int nX = UNITS_GetXPosition(pTarget);
    int nDistance = sub_00000001403BAC50(pUnit, nX, nY);
    if (nDistance < pSearch->nDistance)
    {
        pSearch->pTarget = pTarget;
        pSearch->nDistance = nDistance;
    }
    return 0;
}
