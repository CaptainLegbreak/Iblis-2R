#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct MovePath_1402F0760
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x8];
    unsigned short wDestX;                  // 0x10
    unsigned short wDestY;                  // 0x12
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x38 - 0x0C];
    union
    {
        MovePath_1402F0760* pPath;          // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x110 - 0x40];
    unsigned char nMode110;                 // 0x110
};
struct Target_140313930;
struct Row_1402F0880
{
    int nEvent;                             // 0x00
    int n04;                                // 0x04
    void* p08;                              // 0x08
};
extern Row_1402F0880 g_00000001419011A8[];   // 0x00000001419011A8

void sub_000000014030E450(Target_140313930* target, void*, void*, int value, unsigned char field6, unsigned short field7, unsigned short field9, unsigned char fieldB, unsigned short fieldC, unsigned short fieldE);   // 0x000000014030E450

inline MovePath_1402F0760* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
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
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}

__forceinline void SendMoveToPlace(Target_140313930* pTarget, int nId, unsigned char nEvent, unsigned short nTargetX, unsigned short nTargetY, unsigned char n0B, unsigned short nX, unsigned short nY)
{
    sub_000000014030E450(pTarget, nullptr, nullptr, nId, nEvent, nTargetX, nTargetY, n0B, nX, nY);
}
inline int UNITS_GetId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitId : -1; }
inline int PATH_GetTargetX(MovePath_1402F0760* pPath)
{
    unsigned short n = pPath->wDestX;
    return n;
}
inline int PATH_GetTargetY(MovePath_1402F0760* pPath)
{
    unsigned short n = pPath->wDestY;
    return n;
}
inline unsigned char GetEvent(int nRow) { return g_00000001419011A8[nRow].nEvent; }
inline unsigned char UNITS_GetMode110(D2UnitStrc* pUnit) { return pUnit ? pUnit->nMode110 : 0; }

// Tells a client that another player moves to a place, with the byte the unit keeps at 0x110.
// 0x00000001402F0760
void sub_00000001402F0760(D2GameStrc* pGame, D2UnitStrc* pUnit, Target_140313930* pTarget, int nRow)
{
    MovePath_1402F0760* pPath = UNITS_GetDynamicPath(pUnit);
    const int nMode = pUnit->nMode110;
    SendMoveToPlace(pTarget, UNITS_GetId(pUnit), GetEvent(nRow), PATH_GetTargetX(pPath), PATH_GetTargetY(pPath), nMode, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit));
}
