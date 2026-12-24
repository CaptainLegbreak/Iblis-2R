#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2ActiveRoomStrc;
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct IAllocator_415AEB00
{
    virtual void sub_00();
    virtual void sub_08();
    virtual void sub_10();
    virtual void sub_18();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Params_140362E60
{
    int nType;                              // 0x00
    int n04;                                // 0x04
    long long n08;                          // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    long long n18;                          // 0x18
    int nFirst;                             // 0x20
    int nSecond;                            // 0x24
    int nThird;                             // 0x28
    int n2C;                                // 0x2C
    long long n30, n38, n40, n48, n50;      // 0x30
};

struct UnitList
{
    D2UnitStrc** pData;                     // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    UnitList() : pData(nullptr), nSize(0), nCapacity(0)
    {
    }

    ~UnitList()
    {
        if (nCapacity >= 0)
            sub_0000000140B3AC60()->Free(pData);
    }

    D2UnitStrc** begin()
    {
        return pData;
    }

    D2UnitStrc** end()
    {
        return pData + nSize;
    }
};

struct Event_140362E60
{
    UnitList aUnits;                        // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x18
    void* p20;                              // 0x20
    Params_140362E60* pParams;              // 0x28
    int n30;                                // 0x30
    int nFirst;                             // 0x34
    int nSecond;                            // 0x38
    int nThird;                             // 0x3C
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140295F50(unsigned char nQueue, Event_140362E60* pEvent);   // 0x0000000140295F50
int sub_000000014023D560(D2UnitStrc* pUnit);   // 0x000000014023D560
int sub_000000014032E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x000000014032E420

inline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType != 0)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// The first unit in range that a unit may attack, or null.
// 0x000000014041ACA0
D2UnitStrc* sub_000000014041ACA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nRange)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    Params_140362E60 tParams{};
    tParams.nType = 0x1002;
    tParams.pUnit = pUnit;
    tParams.nFirst = nX;
    tParams.nSecond = nY;
    tParams.nThird = nRange;
    Event_140362E60 tSearch{};
    tSearch.pRoom = pRoom;
    
    tSearch.n30 = 0;
    tSearch.pParams = &tParams;
tSearch.p20 = nullptr;
    tSearch.nFirst = nX;
    tSearch.nSecond = nY;
    tSearch.nThird = nRange;
    sub_0000000140295F50(pGame->nItemsTxtVersion, &tSearch);
    for (D2UnitStrc* pTarget : tSearch.aUnits)
    {
        if (sub_000000014023D560(pTarget)) { if (sub_000000014032E420(pGame, pUnit, pTarget, true)) return pTarget; }
    }
    return nullptr;
}
