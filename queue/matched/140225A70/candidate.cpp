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
struct Record_1400670E0
{
    char aPad000[0x32];
    short nBaseId;                          // 0x032
    char aPad034[0x1C8];
};
struct D2DataTablesStrc
{
    char aPad000[0xF60];
    int nMonStats;                          // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2ActiveRoomStrc;

Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
int sub_0000000140224A70(Unit* pUnit, int nSize);   // 0x0000000140224A70
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140223CB0(D2UnitStrc* pUnit, int nMode);   // 0x0000000140223CB0
// iblis: differs the same object under the type this unit uses
void sub_0000000140225D80(D2DynamicPathStrc* pPath, int nMask);   // 0x0000000140225D80
void sub_0000000140223A00(D2UnitStrc* pUnit);   // 0x0000000140223A00

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }

// The unit's size is kept until its type or class changes.
inline int UNITS_GetCachedSizeX(Unit* pUnit)
{
    if (pUnit->nSizeType != pUnit->nType || pUnit->nSizeId != pUnit->nId)
    {
        pUnit->nSizeType = pUnit->nType;
        pUnit->nSizeId = pUnit->nId;
        pUnit->nSizeX = sub_0000000140237600(Cast(pUnit));
        pUnit->nSizeY = sub_00000001402376B0(Cast(pUnit));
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
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, nId);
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
    int nPattern = sub_0000000140224A70(pUnit, UNITS_GetCachedSizeX(pUnit));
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
// 0x0000000140225A70
void sub_0000000140225A70(Unit* pUnit)
{
    const int nType = UNITS_GetType(pUnit);
    D2_ASSERT(nType == 1);
    D2DynamicPathStrc* pPath = pUnit->pPath_38;
    if (pPath && pPath->nFootprintMask == 0x8000)
    {
        const int nPattern = PATH_GetCollisionPattern(pUnit);
        if (UNITS_GetRoom(Cast(pUnit)))
        {
            sub_0000000140223CB0(Cast(pUnit), 1);
            UNITS_GetDynamicPath(pUnit)->nMode = nPattern;
            sub_0000000140225D80(pPath, 0x100);
            sub_0000000140223A00(Cast(pUnit));
        }
        else
        {
            UNITS_GetDynamicPath(pUnit)->nMode = nPattern;
            sub_0000000140225D80(pPath, 0x100);
        }
    }
}
