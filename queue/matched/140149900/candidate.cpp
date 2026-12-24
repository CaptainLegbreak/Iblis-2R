#include "D2Assert.h"
#include <cstring>
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Unit {char unknown[0x1bd];unsigned char tableIndex;};
Unit* sub_000000014006B290(int); // 0x000000014006B290
extern int g_PlayerIndex; // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF; // 0x0000000141C78ABF

struct Record_140149900
{
    char pad00[2];
    char szName[0x10E - 2];                 // 0x02
};
struct D2DataTablesStrc
{
    char pad0000[0x1510];
    Record_140149900* p1530;                // 0x1530
    int n1538;                              // 0x1538
};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pReserved;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

struct Table;
Table* sub_00000001402814D0();   // 0x00000001402814D0
void sub_00000001401468E0(int nRecord);   // 0x00000001401468E0
void sub_0000000140146D30(int nRecord);   // 0x0000000140146D30

struct State_140149900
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
extern State_140149900 g_0000000141DEBC30;   // 0x0000000141DEBC30
// iblis: differs the whole state that starts with the switch; it is cleared as one here
extern bool g_0000000141DEBBF0;   // 0x0000000141DEBBF0
extern unsigned int g_0000000141DEBBFC;   // 0x0000000141DEBBFC
extern void* g_0000000141DEBC00;   // 0x0000000141DEBC00
// iblis: differs cleared as eight bytes here

inline unsigned char TableIndex_140149900()
{
    unsigned char nIndex;
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        nIndex = pPlayer ? pPlayer->tableIndex : 0;
    }
    else
    {
        nIndex = g_0000000141C78ABF;
    }
    D2_ASSERT(nIndex >= 1 && nIndex <= 3);
    return nIndex;
}

// Clears the panel's state, makes its two tables and prepares every record of the player's data table.
// 0x0000000140149900
void sub_0000000140149900()
{
    g_0000000141DEBC30.pOwner = nullptr;
    GetTickCount();
    memset(&g_0000000141DEBC30, 0, sizeof(g_0000000141DEBC30));
    g_0000000141DEBC30.pFirst = sub_00000001402814D0();
    g_0000000141DEBC30.pSecond = sub_00000001402814D0();
    g_0000000141DEBC30.nChosen = 0;
    g_0000000141DEBC00 = nullptr;
    g_0000000141DEBBF0 = false;
    g_0000000141DEBBFC = 0;
    D2DataTablesStrc* pTables = g_aDataTables[TableIndex_140149900()].pDataTables;
    for (int i = 0; i < pTables->n1538; ++i)
    {
        sub_00000001401468E0(i);
        if (pTables->p1530[i].szName[0])
            sub_0000000140146D30(i);
    }
}
