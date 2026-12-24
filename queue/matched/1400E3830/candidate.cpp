#include "D2Assert.h"

struct Context_1401203D0
{
    void* pInterface;
};

struct Client_1400E3830
{
    char unk0x00[0x80];
    Context_1401203D0* (*pfnContextInit)(void* pContextData);   // 0x80
};

extern Client_1400E3830* g_0000000141E51BB0;   // 0x0000000141E51BB0
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern bool g_0000000141DD23A9;   // 0x0000000141DD23A9
extern unsigned char g_0000000141DD23AA;   // 0x0000000141DD23AA
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

struct Row_1400E3830
{
    char unk0x00[0x68];
    int aMonsters[9];                       // 0x68
};

struct D2DataTablesStrc
{
    char unk0x000[0x100];
    Row_1400E3830* acts;                   // 0x100
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Packet_1400E3830
{
    unsigned char nType;                    // 0x00
    unsigned char nKind;                    // 0x01
    unsigned short nMonster;                // 0x02
};

struct Achievements_140754CE0;
void sub_0000000140754CE0(void* pThis, unsigned char nId, unsigned char nStep);   // 0x0000000140754CE0

static __forceinline Context_1401203D0* GetContext()
{
    if (g_0000000141E51BB0)
    {
        Context_1401203D0* (*pfnContextInit)(void* pContextData) = g_0000000141E51BB0->pfnContextInit;
        return pfnContextInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}

static __forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Marks the step of achievement 20 that stands for the monster in the packet: the step is the monster's place among
// the valid monsters of the first five rows of the version's table.
// 0x00000001400E3830
void sub_00000001400E3830(const Packet_1400E3830* pPacket)
{
    Packet_1400E3830 tPacket = *pPacket;
    if (tPacket.nKind != 0)
        return;
    unsigned char nVersion = g_0000000141C78ABF;
    if (!GetContext()->pInterface || !(*(bool*)&g_0000000141DD23AA) || !g_0000000141DD23A9)
        return;
    bool bFound = false;
    unsigned char nStep = 0;
    int nMonster = tPacket.nMonster;
    for (int i = 0; i < 5 && !bFound; ++i)
    {
        for (int j = 0; j < 9; ++j)
        {
            int nId = GetDataTables(nVersion)->acts[i].aMonsters[j];
            if (nId >= 1 && nId <= 0x89)
            {
                if (nId == nMonster)
                {
                    sub_0000000140754CE0(&g_0000000141E51BB0, 20, nStep);
                    bFound = true;
                    break;
                }
                ++nStep;
            }
        }
    }
}
