#include "D2Assert.h"

struct Context_140145EC0
{
    void* pInterface;
};

struct Client_1400FFA10
{
    char unk0x00[0x80];
    Context_140145EC0* (*pfnContextInit)(void* pContextData);   // 0x80
};

struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8
// iblis: differs only the first interface pointer of the Steam context is tested here
extern bool g_0000000141EC1681;   // 0x0000000141EC1681
extern unsigned char g_0000000141EC1682;   // 0x0000000141EC1682
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

struct Row_1400FFA10
{
    char unk0x00[0x68];
    int aMonsters[9];                       // 0x68
};

struct D2DataTablesStrc
{
    char unk0x000[0x100];
    Row_1400FFA10* acts;                   // 0x100
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Packet_1400FFA10
{
    unsigned char nType;                    // 0x00
    unsigned char nKind;                    // 0x01
    unsigned short nMonster;                // 0x02
};

struct Achievements_1407C5730;
void sub_00000001407C5730(void* pThis, unsigned char nId, unsigned char nStep);   // 0x00000001407C5730

static __forceinline Context_140145EC0* GetContext()
{
    if ((*(Client_1400FFA10**)&g_0000000141F40E20))
    {
        Context_140145EC0* (*pfnContextInit)(void* pContextData) = (*(Client_1400FFA10**)&g_0000000141F40E20)->pfnContextInit;
        return pfnContextInit(g_000000014198BDE8);
    }
    return &g_000000014198BDF8;
}

static __forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Marks the step of achievement 20 that stands for the monster in the packet: the step is the monster's place among
// the valid monsters of the first five rows of the version's table.
// 0x00000001400FFA10
void sub_00000001400FFA10(const Packet_1400FFA10* pPacket)
{
    Packet_1400FFA10 tPacket = *pPacket;
    if (tPacket.nKind != 0)
        return;
    unsigned char nVersion = g_0000000141D67CD0;
    if (!GetContext()->pInterface || !(*(bool*)&g_0000000141EC1682) || !g_0000000141EC1681)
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
                    sub_00000001407C5730((Client_1400FFA10**)&g_0000000141F40E20, 20, nStep);
                    bFound = true;
                    break;
                }
                ++nStep;
            }
        }
    }
}
