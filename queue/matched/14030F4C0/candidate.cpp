#include "D2Assert.h"
#include <cstring>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;

struct StatList
{
    char unk0x000[0x1C];
    int flags;                              // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int StatFlags[6];              // 0xAF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x88 - 0xC];
    StatList* stats;                        // 0x088
    char unk0x090[0x158 - 0x90];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    uint8_t nVersion;                       // 0x1BD
};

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

struct Target_140313930
{
    int nId;                                // 0x000
    char unk0x004[0x26C - 0x4];
    int type;                               // 0x26C
    int id;                                 // 0x270
    char unk0x2A4[4];
    D2UnitStrc* unit;                       // 0x278
    char unk0x2B0[0x30];
    D2GameStrc* pSession;                   // 0x2B0
    char unk0x2E8[0x4E0 - 0x2B8];
    unsigned int flags;                     // 0x4E0
};

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
    StringRange_140313930() : pBegin(nullptr), pEnd(nullptr) {}
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830
void D2GAME_PACKETS_SendPacket(Target_140313930* pTarget);   // 0x00000001403147B0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
void sub_0000000140313450(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x0000000140313450

struct PlayerName
{
    char sz[61];

    PlayerName() { memset(sz, 0, sizeof(sz)); }
};

#pragma pack(push, 1)
struct Packet_14030F4C0
{
    uint8_t nHeader;                        // 0x00
    int nUnitId;                            // 0x01
    uint8_t nClass;                         // 0x05
    PlayerName tName;                       // 0x06
    uint16_t nX;                            // 0x43
    uint16_t nY;                            // 0x45
};
#pragma pack(pop)

inline void SendRange(Target_140313930* pTarget, const StringRange_140313930& t)
{
    D2GAME_PACKETS_SendPacket(pTarget);
    StringRange_140313930 tRange = t;
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

inline void SendPacket(Target_140313930* pTarget, Packet_14030F4C0& tPacket)
{
    if (pTarget)
    {
        StringRange_140313930 tRange;
        tRange.pBegin = reinterpret_cast<const char*>(&tPacket);
        tRange.pEnd = tRange.pBegin + sizeof(tPacket);
        SendRange(pTarget, tRange);
        return;
    }
    D2_ASSERT(false);
}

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

inline bool HasState186(D2UnitStrc* pUnit)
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
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > 186 && pUnit->stats && pUnit->stats->flags < 0
        && (pUnit->stats->StatFlags[186 / 32] & (1 << (186 % 32)));
}

template <int N>
inline void CopyName(char* szDest, const char* szSource)
{
    size_t nLength = strlen(szSource);
    size_t nCopy = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

// Tells a client that a player has come near: id, class, name and place, then how the two stand to each other.
// 0x000000014030F4C0
void sub_000000014030F4C0(Target_140313930* pTarget, int nUnitId, uint8_t nClass, const char* szName, uint16_t nX, uint16_t nY)
{
    D2UnitStrc* pPlayer = nullptr;
    Packet_14030F4C0 tPacket = Packet_14030F4C0();
    tPacket.nHeader = 0x59;
    tPacket.nUnitId = nUnitId;
    tPacket.nClass = nClass;
    CopyName<61>(tPacket.tName.sz, szName);
    tPacket.nX = nX;
    tPacket.nY = nY;
    SendPacket(pTarget, tPacket);
    if (pTarget->flags & 1)
        pPlayer = pTarget->unit;
    else if (pTarget->unit)
    {
        D2UnitStrc* pUnit = sub_000000014032BC80(pTarget->pSession, pTarget->type, pTarget->id);
        if (!pUnit)
            pTarget->unit = nullptr;
        pPlayer = pUnit;
    }
    D2UnitStrc* pOther = FindUnit(pTarget->pSession, 0, nUnitId);
    if (pOther && !HasState186(pOther))
        sub_0000000140313450(pPlayer, pOther);
}
