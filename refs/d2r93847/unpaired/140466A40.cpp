// 0x0000000140466A40  Source/D2Game/Missiles/MissMode.cpp
// D2R: moves the missile's path onto its target unit's position and room (0x140381890), asserting the target has a
// room and that the move succeeded (BC_ASSERT sites as in the verified 0x140097790).
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_0000000140381890(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140381890
// iblis: differs returns whether the path was placed (this caller asserts on it as fRet)

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140466A40
void sub_0000000140466A40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pMissile);
    if (!pTarget || !pPath)
    {
        return;
    }

    D2ActiveRoomStrc* hDestRoom = UNITS_GetRoom(pTarget);
    if (hDestRoom == nullptr)
    {
        if ([&](...) -> bool
        {
#line 2261 "D2Game\\src\\Missiles\\MissMode.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: hDestRoom != nullptr" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return;
    }

    const int nY = UNITS_GetClientY(pTarget);
    const int nX = UNITS_GetClientX(pTarget);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    const int fRet = sub_0000000140381890(pPath, pMissile, pRoom, nX, nY);
    if (!fRet)
    {
        if ([&](...) -> bool
        {
#line 2265 "D2Game\\src\\Missiles\\MissMode.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: fRet" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
}
