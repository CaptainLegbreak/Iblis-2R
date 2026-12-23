#include "D2Assert.h"

// Client unit: hands the unit's room, position and cached size to 0x1402CB030 with the table entry the context names.

struct D2ActiveRoomStrc;
struct Unit;
struct Unit_14006EC60;
struct Record_1400DD730;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char _unk0x08[0x10 - 0x08];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x178 - 0x40];
    int cachedType;                         // 0x178
    int cachedClass;                        // 0x17C
    int cachedSizeX;                        // 0x180
    int cachedSizeY;                        // 0x184
    char _unk0x188[0x1BD - 0x188];
    unsigned char nDataSet;                 // 0x1BD
};

struct TableEntry_1419E6830
{
    void* pData;                            // 0x00
    void* pExtra;                           // 0x08
};

struct Context_140132C00
{
    char _unk0x00[0x08];
    int nIndex;                             // 0x08
};

struct UnitInfo_140132C00
{
    D2UnitStrc* pUnit;                      // 0x00
    Unit* pOwner;                           // 0x08
    Record_1400DD730* pRecord;              // 0x10
};

extern TableEntry_1419E6830 g_00000001419E6830[];   // 0x00000001419E6830

Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void* sub_00000001402CB030(unsigned char nDataSet, D2ActiveRoomStrc* pRoom, int nX, int nY, void* pData, UnitInfo_140132C00* pInfo, int nSize, int nFlags);   // 0x00000001402CB030

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosX;
        }
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosY;
        }
        return 0;
    }
}

inline int GetCachedSizeX(D2UnitStrc* p)
{
    if (p->cachedType != p->dwUnitType || p->cachedClass != p->dwClassId)
    {
        p->cachedClass = p->dwClassId;
        p->cachedType = p->dwUnitType;
        p->cachedSizeX = sub_000000014027E550(p);
        p->cachedSizeY = sub_000000014027E600(p);
    }
    return p->cachedSizeX;
}

// 0x0000000140132C00
void* sub_0000000140132C00(Context_140132C00* pContext, D2UnitStrc** ppUnit)
{
    D2UnitStrc* pUnit = *ppUnit;
    void* pResult = 0;
    if (g_00000001419E6830[pContext->nIndex].pData)
    {
        UnitInfo_140132C00 tInfo;
        tInfo.pUnit = pUnit;
        unsigned char nDataSet;
        if (!pUnit)
        {
            nDataSet = 0;
        }
        else
        {
            nDataSet = pUnit->nDataSet;
        }
        tInfo.pOwner = sub_000000014006EC60((Unit_14006EC60*)pUnit);
        int nClassId = (pUnit && pUnit->dwUnitType == 3) ? pUnit->dwClassId : 0;
        tInfo.pRecord = sub_00000001400DD730(nDataSet, nClassId);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        int nX = UNITS_GetX(pUnit);
        int nY = UNITS_GetY(pUnit);
        int nSize = GetCachedSizeX(pUnit);
        pResult = sub_00000001402CB030(nDataSet, pRoom, nX, nY, g_00000001419E6830[pContext->nIndex].pData, &tInfo, nSize, 0x180);
    }
    return pResult;
}
