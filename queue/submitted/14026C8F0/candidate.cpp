// Iblis-Codex: PATH_SetUnitAliveCollision (Source/D2Common/PATH/Path.cpp). D2R dropped the "skip" argument.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char aPad000[0x5C];
    int nMode;                  // 0x5C
    int nFootprintMask;                     // 0x60
};
struct Unit
{
    int nType;                              // 0x000
    int nId;                                // 0x004
    char aPad008[0x30];
    D2DynamicPathStrc* pPath_38;               // 0x038
    char aPad040[0x138];
    int nSizeType;                          // 0x178
    int nSizeId;                            // 0x17C
    int nSizeX;                             // 0x180
    int nSizeY;                             // 0x184
    char aPad188[0x35];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14006CAE0
{
    char aPad000[0x32];
    short nBaseId;                          // 0x032
    char aPad034[0x1C8];
};
struct D2DataTablesStrc
{
    char aPad000[0xF98];
    int nMonStats;                          // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2ActiveRoomStrc;

Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
int sub_000000014026B8F0(Unit* pUnit, int nSize);   // 0x000000014026B8F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014026AB30(D2UnitStrc* pUnit, int nMode);   // 0x000000014026AB30
// iblis: differs the same object under the type this unit uses
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nMask);   // 0x000000014026CC80
void sub_000000014026A880(D2UnitStrc* pUnit);   // 0x000000014026A880

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }

// The unit's size is kept until its type or class changes.
inline int UNITS_GetCachedSizeX(Unit* pUnit)
{
    if (pUnit->nSizeType != pUnit->nType || pUnit->nSizeId != pUnit->nId)
    {
        pUnit->nSizeType = pUnit->nType;
        pUnit->nSizeId = pUnit->nId;
        pUnit->nSizeX = sub_000000014027E550(Cast(pUnit));
        pUnit->nSizeY = sub_000000014027E600(Cast(pUnit));
    }
    return pUnit->nSizeX;
}
inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int MONSTERS_GetBaseId(Unit* pUnit)
{
    int nId = pUnit->nId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;
}
inline bool DATATBLS_IsMonStatsId(unsigned char nVersion, int nId)
{
    return nId >= 0 && nId < GetDataTables(nVersion)->nMonStats;
}
inline unsigned char UNITS_GetVersion(Unit* pUnit) { return pUnit ? pUnit->nVersion : 0; }
inline short MONSTERS_GetClass(Unit* pUnit)
{
    if (pUnit->nType != 1)
        return -1;
    const int nId = MONSTERS_GetBaseId(pUnit);
    if (!DATATBLS_IsMonStatsId(UNITS_GetVersion(pUnit), nId))
        return -1;
    return static_cast<short>(nId);
}
inline int UNITS_GetType(Unit* pUnit) { return pUnit ? pUnit->nType : 6; }
inline int PATH_GetCollisionPattern(Unit* pUnit)
{
    int nPattern = sub_000000014026B8F0(pUnit, UNITS_GetCachedSizeX(pUnit));
    switch (MONSTERS_GetClass(pUnit))
    {
    case 38:
    case 157:
    case 158:
    case 319:
        nPattern = 5;
        break;
    }
    return nPattern;
}
__forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(Unit* pUnit)
{
    D2_ASSERT(pUnit->nType != 5);
    return pUnit->pPath_38;
}

// Gives a living monster's path its collision footprint back.
// 0x000000014026C8F0
void sub_000000014026C8F0(Unit* pUnit)
{
    const int nType = UNITS_GetType(pUnit);
    D2_ASSERT(nType == 1);
    D2DynamicPathStrc* pPath = pUnit->pPath_38;
    if (pPath && pPath->nFootprintMask == 0x8000)
    {
        const int nPattern = PATH_GetCollisionPattern(pUnit);
        if (UNITS_GetRoom(Cast(pUnit)))
        {
            sub_000000014026AB30(Cast(pUnit), 1);
            UNITS_GetDynamicPath(pUnit)->nMode = nPattern;
            sub_000000014026CC80(pPath, 0x100);
            sub_000000014026A880(Cast(pUnit));
        }
        else
        {
            UNITS_GetDynamicPath(pUnit)->nMode = nPattern;
            sub_000000014026CC80(pPath, 0x100);
        }
    }
}
