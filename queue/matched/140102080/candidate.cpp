#include "D2Assert.h"

struct Unit
{
    char unk0x000[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

struct Record_140102080 { unsigned char bytes[232]; };
struct Array_140102080
{
    Record_140102080* data;                           // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;
};
struct Array;
void sub_00000001402660B0(Array* pArray, unsigned long long nRequired);   // 0x00000001402660B0

struct D2DataTablesStrc
{
    char unk0x0000[0x1880];
    Array_140102080 tRecords_1880;                         // 0x1880
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pReserved;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

#pragma pack(push, 1)
struct Packet_140102080
{
    unsigned char nType;                    // 0x00
    unsigned char nKind;                    // 0x01
    unsigned short unk0x02;                 // 0x02
    unsigned short nIndex;                  // 0x04
    Record_140102080 tRecord;                         // 0x06
};
#pragma pack(pop)

static __forceinline unsigned char GetVersion()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        return pUnit ? pUnit->tableIndex : 0;
    }
    return g_0000000141D67CD0;
}

static __forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Stores the record from the packet in the active version's table, growing the table to the index when needed.
// 0x0000000140102080
void sub_0000000140102080(const Packet_140102080* pPacket)
{
    if (pPacket->nKind != 0)
        return;
    D2DataTablesStrc* pDataTables = GetDataTables(GetVersion());
    unsigned long long nIndex = pPacket->nIndex;
    if (pDataTables->tRecords_1880.size <= nIndex)
        sub_00000001402660B0(reinterpret_cast<Array*>(&pDataTables->tRecords_1880), nIndex + 1);
    pDataTables->tRecords_1880.data[nIndex] = pPacket->tRecord;
}
