#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct StatList
{
    char unk0x000[0x1C];
    int flags;                              // 0x01C
    char unk0x020[0xAF0 - 0x020];
    unsigned int StatFlags[6];              // 0xB30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x88 - 0x00C];
    StatList* stats;                        // 0x088
    char unk0x090[0x158 - 0x090];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    uint8_t nVersion;                       // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
typedef bool (*PlayerAction_141574160)(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther, int bOn);
extern const PlayerAction_141574160 g_0000000141574160[8];   // 0x0000000141574160

// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown type.
// (Verified on its own; repeated here because the original keeps its registers across the call.)
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

#pragma pack(push, 1)
struct Packet_140306D40
{
    uint8_t nHeader;                        // 0x00
    uint8_t nAction;                        // 0x01  low seven bits: the action, top bit: on
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

template <int N>
inline bool HasState(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    const uint8_t nVersion = pUnit->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > N && pUnit->stats && pUnit->stats->flags < 0
        && (pUnit->stats->StatFlags[N / 32] & (1 << (N % 32)));
}

// A player's action on another player (or on themselves, for the last kind): looks the other one up and hands both to the
// action's handler. 0 when the handler took it, 1 otherwise.
// 0x0000000140306D40
int sub_0000000140306D40(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_140306D40* pPacket, int nSize)
{
    D2_ASSERT(nSize == 6);
    const Packet_140306D40 tPacket = *pPacket;
    const uint8_t nAction = tPacket.nAction & 0x7F;
    if (nAction >= 8)
        return 1;
    D2UnitStrc* pOther = FindUnit(pGame, 0, tPacket.nUnitId);
    if (!pOther)
        return 1;
    if (pOther == pPlayer && nAction != 7 || pOther != pPlayer && nAction == 7)
        return 1;
    if (HasState<7>(pOther) || HasState<186>(pOther))
        return 1;
    PlayerAction_141574160 pfnAction = g_0000000141574160[tPacket.nAction & 0x7F];
    D2_ASSERT(pfnAction);
    if (!pfnAction(pGame, pPlayer, pOther, tPacket.nAction > 0x7F))
        return 1;
    return 0;
}
