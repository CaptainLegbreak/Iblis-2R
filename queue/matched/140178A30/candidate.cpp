#include "D2Assert.h"
#include <cstring>
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Unit {char unknown[0x1bd];unsigned char tableIndex;};
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
extern int g_PlayerIndex; // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0; // 0x0000000141D67CD0

struct Record_140178A30
{
    char pad00[2];
    char szName[0x10E - 2];                 // 0x02
};
struct D2DataTablesStrc
{
    char pad0000[0x1530];
    Record_140178A30* p1530;                // 0x1530
    int n1538;                              // 0x1538
};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pReserved;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

struct Table;
Table* sub_00000001402CA9C0();   // 0x00000001402CA9C0
void sub_0000000140175520(int nRecord);   // 0x0000000140175520
void sub_0000000140175970(int nRecord);   // 0x0000000140175970

struct State_140178A30
{
    bool bActive;                           // 0x000
    int nChosen;                            // 0x004
    char pad008[0xD8 - 8];
    Table* pFirst;                          // 0x0D8
    Table* pSecond;                         // 0x0E0
    char pad0E8[0x178 - 0xE8];
    void* pOwner;                           // 0x178
    char pad180[8];
};
extern State_140178A30 g_0000000141EDAEA0;   // 0x0000000141EDAEA0
// iblis: differs the whole state that starts with the switch; it is cleared as one here
extern bool g_0000000141EDAE50;   // 0x0000000141EDAE50
// iblis: differs only the first byte is cleared here
extern unsigned int g_0000000141EDAE5C;   // 0x0000000141EDAE5C
extern void* g_0000000141EDAE60;   // 0x0000000141EDAE60
// iblis: differs cleared as eight bytes here

inline unsigned char TableIndex_140178A30()
{
    unsigned char nIndex;
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        nIndex = pPlayer ? pPlayer->tableIndex : 0;
    }
    else
    {
        nIndex = g_0000000141D67CD0;
    }
    D2_ASSERT(nIndex >= 1 && nIndex <= 3);
    return nIndex;
}

// Clears the panel's state, makes its two tables and prepares every record of the player's data table.
// 0x0000000140178A30
void sub_0000000140178A30()
{
    g_0000000141EDAEA0.pOwner = nullptr;
    GetTickCount();
    memset(&g_0000000141EDAEA0, 0, sizeof(g_0000000141EDAEA0));
    g_0000000141EDAEA0.pFirst = sub_00000001402CA9C0();
    g_0000000141EDAEA0.pSecond = sub_00000001402CA9C0();
    g_0000000141EDAEA0.nChosen = 0;
    g_0000000141EDAE60 = nullptr;
    g_0000000141EDAE50 = false;
    g_0000000141EDAE5C = 0;
    D2DataTablesStrc* pTables = g_aDataTables[TableIndex_140178A30()].pDataTables;
    for (int i = 0; i < pTables->n1538; ++i)
    {
        sub_0000000140175520(i);
        if (pTables->p1530[i].szName[0])
            sub_0000000140175970(i);
    }
}
