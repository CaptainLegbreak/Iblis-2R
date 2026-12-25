#include "D2Assert.h"
// Says whether a monster may not be used for the pet record: 0 when it may (no record, the record's own class, or one of the owner's pets of the
// record's pet type), else 1.
typedef unsigned char uint8_t;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
};
struct D2GameStrc
{
    char aUnknown000[0x106];
    unsigned char version;                  // 0x106
};
struct Record_1401B7560
{
    char aUnknown000[0x110];
    short w110;                             // 0x110
    signed char n112;                       // 0x112
};
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_00000001403188F0(D2UnitStrc* player, int guid);   // 0x00000001403188F0
struct D2DataTablesStrc
{
    char aUnknown0000[0x12E0];
    int count;                              // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned int GetUnitClass(D2UnitStrc* pUnit)
{
    unsigned int nClass = -1;
    if (pUnit)
        nClass = pUnit->dwClassId;
    return nClass;
}
inline unsigned int GetUnitGUID(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->dwUnitId;
    return nId;
}

// 0x000000014043E200
int sub_000000014043E200(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nId)
{
    Record_1401B7560* pRecord = sub_0000000140067390(pGame->version, nId);
    if (!pRecord)
        return 0;
    if (!pRecord->w110)
        return 1;
    int nClass = pRecord->w110;
    unsigned int nUnitClass = GetUnitClass(pUnit);
    if (nClass == (unsigned short)nUnitClass)
        return 0;
    int nPetType = pRecord->n112;
    if (nPetType < 0 || nPetType >= DATATBLS_GetDataTables(pGame->version)->count || !pOwner)
        return 1;
    if (sub_00000001403188F0(pOwner, GetUnitGUID(pUnit)) != nPetType)
        return 1;
    return 0;
}
