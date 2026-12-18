#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    char pad[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    int nType;
    char pad[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct ItemLocation
{
    int nMode;
    int nPage;
    unsigned short nX;
    unsigned short nY;
    int nCell;
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);    // 0x000000014036CFE0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);      // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);      // 0x0000000140341A30
unsigned char sub_000000014036CA10(D2UnitStrc*);      // 0x000000014036CA10

// 0x0000000140382D20
ItemLocation* ITEMS_GetItemLocation(ItemLocation* pLocation, D2UnitStrc* pItem)
{
    pLocation->nMode = UNITS_GetUnitMode(pItem);
    pLocation->nPage = ITEMS_GetInvPage(pItem);
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pItem);

    int nX;
    switch (pItem->nType)
    {
    case 2:
    case 4:
    case 5:
        nX = pItem->pStaticPath->nX;
        break;
    default:
        nX = pItem->pDynamicPath ? PATH_GetXPosition(pItem->pDynamicPath) : 0;
        break;
    }
    pLocation->nX = static_cast<unsigned short>(nX);

    int nY = 0;
    switch (pItem->nType)
    {
    case 2:
    case 4:
    case 5:
        nY = pItem->pStaticPath->nY;
        break;
    default:
        if (pItem->pDynamicPath)
            nY = PATH_GetYPosition(pItem->pDynamicPath);
        break;
    }
    pLocation->nY = static_cast<unsigned short>(nY);
    pLocation->nCell = sub_000000014036CA10(pItem);
    return pLocation;
}
