#include "D2Assert.h"

struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// The player unit as this file reads it: only its data version.
struct PlayerUnit_1400FCC00
{
    char aUnknown000[0x1BD];
    unsigned char nDataVersion;         // 0x1BD
};

extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// The data tables as this file reads them: only the record count it checks.
struct Tables_1400FCC00
{
    char aUnknown000[0xF98];
    int nRecords;                       // 0xF98
};

void sub_00000001400E3B70(unsigned char nVersion, int nIndex, int nFlags);   // 0x00000001400E3B70

#pragma pack(push, 1)
// A message whose record index follows its one-byte header.
struct Message_1400FCC00
{
    unsigned char nType;                // 0x00
    unsigned short nIndex;              // 0x01
};
#pragma pack(pop)

// The data version in use: the player's when there is a player, else the default.
inline unsigned char GetDataVersion_1400FCC00()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        PlayerUnit_1400FCC00* pPlayer = (PlayerUnit_1400FCC00*)sub_0000000140073B10(g_PlayerIndex);
        return pPlayer ? pPlayer->nDataVersion : 0;
    }
    return g_0000000141D67CD0;
}

inline Tables_1400FCC00* GetTables_1400FCC00(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (Tables_1400FCC00*)g_0000000141E14C40[nVersion].pDataTables;
}

// Hands the message's record index on to sub_00000001400E3B70 when it is inside the record table of the current data version.
// 0x00000001400FCC00
void sub_00000001400FCC00(const Message_1400FCC00* pMessage)
{
    unsigned short nIndex = pMessage->nIndex;
    unsigned char nVersion = GetDataVersion_1400FCC00();
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Tables_1400FCC00* pTables = (Tables_1400FCC00*)g_0000000141E14C40[nVersion].pDataTables;
    if (nIndex < pTables->nRecords)
        sub_00000001400E3B70(nVersion, nIndex, 0);
}
