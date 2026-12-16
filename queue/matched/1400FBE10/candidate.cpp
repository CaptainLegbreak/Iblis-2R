#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;

struct Unit_1400FBE10
{
    char unk0x000[0x1BD];
    uint8_t nVersion;                       // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1268];
    int nRecords_1268;                      // 0x1268
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_0000000140076C00(Unit* pUnit, int nIndex);   // 0x0000000140076C00

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

#pragma pack(push, 1)
struct Unk1400FBE10Packet
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitId;                  // 0x02
    unsigned short nIndex;                  // 0x06
};
#pragma pack(pop)

// Finds the packet's unit and, when the 16-bit index is below the count at 0x1268 of the unit's
// data tables, passes the unit and the index on.
// 0x00000001400FBE10
void sub_00000001400FBE10(const Unk1400FBE10Packet* pPacket)
{
    unsigned short nIndex = pPacket->nIndex;
    Unit* pUnit = sub_000000014006DD30(pPacket->dwUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(((Unit_1400FBE10*)pUnit)->nVersion);
    if (nIndex < pTables->nRecords_1268)
        sub_0000000140076C00(pUnit, nIndex);
}
