// 0x00000001400E3CC0  a monster's mode changed: clear the class's two counters for that mode, then refresh its modes
#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2UnitStrc
{
    unsigned dwUnitType;                    // 0x00
    unsigned dwClassId;                     // 0x04
    char unk0x08[4];
    int dwAnimMode;                         // 0x0C
    char unk0x10[0x40 - 0x10];
    void* pDynamicPath;                     // 0x40
    char unk0x48[0x58 - 0x48];
    int nDynamicMode;                       // 0x58
    char unk0x5C[0x1BD - 0x5C];
    uint8_t nDataVersion;                   // 0x1BD
};
struct D2ActiveRoomStrc;
struct D2DataTablesStrc
{
    char unk0x00[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct ModeCounters_1400E3CC0
{
    int aFirst[20];
    int aSecond[20];
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern ModeCounters_1400E3CC0* g_0000000141E11CC8;   // 0x0000000141E11CC8
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A
void sub_0000000140293F90(D2UnitStrc* pUnit, unsigned* pType, unsigned* pClass, int* pMode);   // 0x0000000140293F90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Unit_1400E0920;
void sub_00000001400E0920(Unit_1400E0920* pUnit, int bForce);   // 0x00000001400E0920

inline D2DataTablesSlotStrc* DATATBLS_GetDataTablesSlot(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_aDataTables[nVersion];
}
inline D2DataTablesStrc* UNITS_GetDataTables(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit && pUnit->nDataVersion >= 1 && pUnit->nDataVersion <= 3);
    return g_aDataTables[pUnit->nDataVersion].pDataTables;
}

// 0x00000001400E3CC0
void sub_00000001400E3CC0(D2UnitStrc* pUnit)
{
    unsigned nType;
    unsigned nClass;
    int nMode;
    if (!pUnit)
    {
        nType = 6;
        nMode = 0;
        nClass = -1;
    }
    else
    {
        nType = pUnit->dwUnitType;
        nClass = pUnit->dwClassId;
        if (nType <= 1 && pUnit->pDynamicPath)
            nMode = pUnit->nDynamicMode;
        else
            nMode = pUnit->dwAnimMode;
    }
    sub_0000000140293F90(pUnit, &nType, &nClass, &nMode);
    if (nType != 1)
        return;
    if ((int)nClass >= UNITS_GetDataTables(pUnit)->nMonStatsTxtRecordCount)
        return;
    int* pCounter = &g_0000000141E11CC8[(int)nClass].aFirst[nMode];
    pCounter[0] = 0;
    pCounter[20] = 0;
    int bForce = 1;
    if (!UNITS_GetRoom(pUnit) || *(volatile unsigned char*)&g_0000000141E28F1A)
        bForce = 0;
    sub_00000001400E0920((Unit_1400E0920*)pUnit, bForce);
}
