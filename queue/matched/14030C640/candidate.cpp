#include "D2Assert.h"

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAD0];
    unsigned int aStates[5];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    void* pPlayerData;                      // 0x010
    char unk0x018[0x70];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x57F0];
    unsigned long long nLastPacketTime;     // 0x57F0: when a player last did something, in nanoseconds
};

typedef int (*PacketHandler)(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pPacket, int nSize);
extern PacketHandler g_aPacketHandlers[103];   // 0x0000000141571CD0

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    // non-original: the one-member struct only settles which register holds the counter.
    const struct { unsigned long long nValue; } tNow = { static_cast<unsigned long long>(tCounter.QuadPart) };
    const unsigned long long nFrequency = g_0000000141C2D860();
    return tNow.nValue / nFrequency * 1000000000 + tNow.nValue % nFrequency * 1000000000 / nFrequency;
} 
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}
__forceinline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* stats = pUnit->stats;
    if (!stats || stats->dwFlags >= 0)
        return false;
    if (stats->aStates[nState >> 5] & (1u << (nState & 31)))
        return true;
    return false;
}
inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    } 
}

// Hands a packet from a player to its handler, unless the player is dead (or in state 54) and the packet isn't one for the dead.
// 0x000000014030C640
int sub_000000014030C640(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pPacket, int nSize)
{
    const unsigned char nId = pPacket[0];
    D2_ASSERT(nId < 103);
    PacketHandler* pHandler = &g_aPacketHandlers[nId];
    D2_ASSERT(*pHandler);
    int bBlocked;
    switch (nId)
    {
    case 63:
        bBlocked = UNITS_GetMode(pPlayer) != 17;
        break;
    case 60:
        bBlocked = 0;
        break;
    default:
        bBlocked = SUNIT_IsDead(pPlayer) || STATES_CheckState(pPlayer, 54);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
    case 66:
        bBlocked = SUNIT_IsDead(pPlayer);
        break;
    }
    int nResult = 0;
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    if (pPlayer->pPlayerData && !bBlocked)
    {
        pGame->nLastPacketTime = TIME_GetNanoseconds();
        const PacketHandler pfnHandler = *pHandler;
        nResult = pfnHandler(pGame, pPlayer, pPacket, nSize);
    }
    return nResult;
}
