// Clears a unit's transient state: path, update and stat-list flags, the state bits, and the type's own flags.
#include "D2Assert.h"
#include <string.h>

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x48];
    D2StatListStrc* pNext;                  // 0x68
    char unk0x70[0x60];
    D2StatListStrc* first;               // 0xD0
    char unk0xD8[0x30];
    void* pUnk108;                          // 0x108
};
struct D2StaticPathStrc
{
    char unk0x00[0x21];
    unsigned char nFlags;                   // 0x21
};
struct D2DynamicPathStrc
{
    char unk0x00[0x48];
    unsigned int dwFlags;                   // 0x48
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    unsigned short nFlags30;                // 0x30
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0xC];
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2ItemDataStrc* pItemData;          // 0x010
    };
    char unk0x018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    unsigned long long nStates;             // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct Obj_1403BB6B0;
struct Unit;
struct Unit140255130;
void sub_00000001403BB6B0(Obj_1403BB6B0* pThis);   // 0x00000001403BB6B0
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0
int* sub_0000000140255130(Unit140255130* pUnit);   // 0x0000000140255130
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
struct DataSet_140254950
{
    unsigned char nValue;
    DataSet_140254950(unsigned char n) : nValue(n) {}
};
void sub_0000000140254950(DataSet_140254950 nVersion, D2StatListStrc* pStatList);   // 0x0000000140254950
// iblis: differs the data set byte is passed as a one-byte class
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void UNITS_ClearPathFlag(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->nFlags = 0;
        break;
    default:
        UNITS_GetDynamicPath(pUnit)->dwFlags &= ~2;
        break;
    }
}

__forceinline void STATLIST_ClearDirtyFlag(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && (pStatList->dwFlags & 0x100))
    {
        pStatList->dwFlags &= ~0x100;
        D2StatListStrc* pStatListEx = pUnit->stats;
        if (pStatListEx && pStatListEx->dwFlags < 0)
        {
            for (D2StatListStrc* pList = pStatListEx->first; pList; pList = pList->pNext)
            {
                if (pList->dwFlags & 0x80)
                {
                    sub_0000000140254950(pUnit->nDataSet, pList);
                    break;
                }
            }
        }
    }
}

inline void MONSTERS_ClearMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nFlags30 &= ~nFlag;
}

inline void ITEMS_ClearItemFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit && pUnit->dwUnitType == 4 && pUnit->pItemData)
        pUnit->pItemData->dwItemFlags &= ~nFlag;
}

// 0x0000000140377CF0
void sub_0000000140377CF0(void* pGame, D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    D2StatListStrc* pStatListEx = pUnit->stats;
    if (pStatListEx && pStatListEx->dwFlags < 0)
        pStatListEx->pUnk108 = nullptr;

    sub_00000001403BB6B0(reinterpret_cast<Obj_1403BB6B0*>(pUnit));
    pUnit->dwFlagEx &= ~0x11;
    UNITS_ClearPathFlag(pUnit);
    pUnit->dwFlagEx &= ~0x8400;
    pUnit->secondaryFlags &= ~0x201000;

    if (pUnit->secondaryFlags & 0x10000)
    {
        sub_00000001402AA2B0(pUnit);
        pUnit->secondaryFlags |= 0x2000000;
    }
    else
    {
        pUnit->secondaryFlags &= ~0x2000000;
    }
    pUnit->secondaryFlags &= ~0x40010800;

    int* pStateBits = sub_0000000140255130(reinterpret_cast<Unit140255130*>(pUnit));
    if (pStateBits)
        memset(pStateBits, 0, sizeof(int) * (int)((DATATBLS_GetDataTables(pUnit->nDataSet)->nStates + 31) >> 5));

    if (sub_000000014027D6D0(pUnit))
        pUnit->secondaryFlags &= ~1;

    STATLIST_ClearDirtyFlag(pUnit);
    STATLIST_ClearDirtyFlag(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 0:
        STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pUnit), 29, -1, 0);
        pUnit->dwFlagEx &= ~0x100;
        break;
    case 1:
        pUnit->dwFlagEx &= ~0x100;
        if (pUnit->dwFlagEx & 0x800)
        {
            for (int nOnce = 1; nOnce; --nOnce) {}
            pUnit->dwFlagEx &= ~0x800;
            MONSTERS_ClearMonsterFlag(pUnit, 1);
            MONSTERS_ClearMonsterFlag(pUnit, 8);
        }
        pUnit->secondaryFlags &= ~0x40010000;
        break;
    case 2:
        pUnit->dwFlagEx &= ~0x100;
        break;
    case 4:
        pUnit->dwFlagEx &= ~0x1000;
        ITEMS_ClearItemFlag(pUnit, 0x20);
        ITEMS_ClearItemFlag(pUnit, 0x2000);
        break;
    }
}
