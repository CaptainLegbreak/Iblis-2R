#include "D2Assert.h"
#pragma pack(push, 1)
struct Record { char a[0xE8]; };
struct Packet_1400E61B0
{
    unsigned char nId;                      // 0x00
    unsigned char nKind;                    // 0x01
    char pad02[2];
    unsigned short nRecord;                 // 0x04
    Record tRecord;                         // 0x06
};
#pragma pack(pop)
struct Unit
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct Array
{
    Record* next;                           // 0x00
    unsigned long long size;                // 0x08
};
struct D2DataTablesStrc
{
    char pad0000[0x1860];
    Array tRecords1860;                         // 0x1860
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
void sub_000000014021F1D0(Array* a, unsigned long long required);   // 0x000000014021F1D0

inline unsigned char UNITS_GetVersion(Unit* pUnit)
{
    return !pUnit ? 0 : pUnit->nItemsTxtVersion;
}
inline unsigned char GetPlayerVersion()
{
    if (sub_000000014006B290(g_PlayerIndex))
        return UNITS_GetVersion(sub_000000014006B290(g_PlayerIndex));
    return g_0000000141C78ABF;
}
inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Puts a record that the server sent into the tables of the player's version.
// 0x00000001400E61B0
void sub_00000001400E61B0(const Packet_1400E61B0* pPacket)
{
    if (pPacket->nKind)
        return;
    D2DataTablesStrc* pTables = GetTables(GetPlayerVersion());
    const unsigned long long nRecord = pPacket->nRecord;
    if (pTables->tRecords1860.size <= nRecord)
        sub_000000014021F1D0(&pTables->tRecords1860, nRecord + 1);
    pTables->tRecords1860.next[nRecord] = pPacket->tRecord;
}
