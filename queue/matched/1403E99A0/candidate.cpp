// argument 5 of sub_00000001402DFBD0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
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
    char pad0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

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

struct Context_1403E99A0
{
    void* p00;                              // 0x00
    char pad08[8];
    D2UnitStrc* pUnit;                      // 0x10
};

void* sub_00000001402DFBD0(unsigned char nFlag, D2UnitStrc* pUnit, int nX, int nY, int nFifth, int nSixth);   // 0x00000001402DFBD0
void sub_00000001403DD160(void* pTarget, void* pResult);   // 0x00000001403DD160

// 0x00000001403E99A0
void sub_00000001403E99A0(unsigned char nFlag, Context_1403E99A0* pContext)
{
    D2UnitStrc* pUnit = pContext->pUnit;
    void* pResult = sub_00000001402DFBD0(nFlag, pUnit, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0, 0);
    if (pResult)
        sub_00000001403DD160(pContext->p00, pResult);
}
