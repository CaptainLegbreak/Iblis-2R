#include "D2Assert.h"

struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

// The player unit as this file reads it: only its data version.
struct PlayerUnit_1400E0970
{
    char aUnknown000[0x1BD];
    unsigned char nDataVersion;         // 0x1BD
};

extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// The data tables as this file reads them: only the record count it checks.
struct Tables_1400E0970
{
    char aUnknown000[0xF60];
    int nRecords;                       // 0xF98
};

void sub_00000001400CC560(unsigned char nVersion, int nIndex, int nFlags);   // 0x00000001400CC560

#pragma pack(push, 1)
// A message whose record index follows its one-byte header.
struct Message_1400E0970
{
    unsigned char nType;                // 0x00
    unsigned short nIndex;              // 0x01
};
#pragma pack(pop)

// The data version in use: the player's when there is a player, else the default.
inline unsigned char GetDataVersion_1400E0970()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        PlayerUnit_1400E0970* pPlayer = (PlayerUnit_1400E0970*)sub_000000014006B290(g_PlayerIndex);
        return pPlayer ? pPlayer->nDataVersion : 0;
    }
    return g_0000000141C78ABF;
}

inline Tables_1400E0970* GetTables_1400E0970(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (Tables_1400E0970*)g_aDataTables[nVersion].pDataTables;
}

// Hands the message's record index on to sub_00000001400CC560 when it is inside the record table of the current data version.
// 0x00000001400E0970
void sub_00000001400E0970(const Message_1400E0970* pMessage)
{
    unsigned short nIndex = pMessage->nIndex;
    unsigned char nVersion = GetDataVersion_1400E0970();
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Tables_1400E0970* pTables = (Tables_1400E0970*)g_aDataTables[nVersion].pDataTables;
    if (nIndex < pTables->nRecords)
        sub_00000001400CC560(nVersion, nIndex, 0);
}
