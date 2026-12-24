#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;

struct StatList;
struct StatRecord;
struct Unit;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x38 - 0xC];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x88 - 0x40];
    StatList* stats;                        // 0x088
    char unk0x090[0x110 - 0x90];
    uint8_t n110;                           // 0x110
    char unk0x111[0x1BD - 0x111];
    uint8_t tableIndex;                     // 0x1BD
};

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

struct Row_1402F0880
{
    int nValue;                             // 0x00
    char unk0x04[0x10 - 0x4];
};
extern Row_1402F0880 g_00000001419011A8[];   // 0x00000001419011A8
int sub_000000014023A4B0(Unit* unit);   // 0x000000014023A4B0
void sub_00000001402F1020(Unit* source, int stat, int value, Unit* target, unsigned short arg5);   // 0x00000001402F1020
// iblis: differs the caller passes the stat id as an int; an unsigned short sets it before the other arguments
StatRecord* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

#pragma pack(push, 1)
struct Packet_1402F09D0
{
    uint8_t nHeader;                        // 0x00
    uint8_t nUnitType;                      // 0x01
    int nUnitId;                            // 0x02
    uint8_t n6;                             // 0x06
    unsigned short nX;                      // 0x07
    unsigned short nY;                      // 0x09
    uint8_t nB;                             // 0x0B
    uint8_t nC;                             // 0x0C
};
#pragma pack(pop)

template <class T>
inline void SendPacket(Target_140313930* pTarget, T& tPacket)
{
    if (pTarget)
    {
        D2GAME_PACKETS_SendPacket(pTarget);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
        return;
    }
    D2_ASSERT(false);
}

// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template <class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        break;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        break;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}

inline void SendStop(Target_140313930* pTarget, uint8_t nUnitType, int nUnitId, uint8_t n6, unsigned short nX, unsigned short nY, uint8_t nB, uint8_t nC)
{
    Packet_1402F09D0 tPacket;
    tPacket.nHeader = 0x0D;
    tPacket.nUnitType = nUnitType;
    tPacket.nUnitId = nUnitId;
    tPacket.n6 = n6;
    tPacket.nX = nX;
    tPacket.nY = nY;
    tPacket.nB = nB;
    tPacket.nC = nC;
    SendPacket(pTarget, tPacket);
}

inline D2UnitStrc* GetPlayer(Target_140313930* pTarget)
{
    if (pTarget->flags & 1)
        return pTarget->unit;
    if (!pTarget->unit)
        return nullptr;
    D2UnitStrc* pUnit = sub_000000014032BC80(pTarget->pSession, pTarget->type, pTarget->id);
    if (!pUnit)
        pTarget->unit = nullptr;
    return pUnit;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) + nLayer, pRecord);
}

// Tells a client that a player has stopped, and where; the player's own client also gets a stat of theirs again.
// 0x00000001402F09D0
void sub_00000001402F09D0(int nUnused, D2UnitStrc* pUnit, Target_140313930* pTarget, int nIndex)
{
    ParamHold<int> t_nIndex(nIndex);
    const int nValue = g_00000001419011A8[t_nIndex.v].nValue;
    D2_ASSERT(pUnit);
    const uint8_t nB = pUnit->n110;
    const uint8_t nC = sub_000000014023A4B0(reinterpret_cast<Unit*>(pUnit));
    SendStop(pTarget, 0, pUnit->dwUnitId, nValue, UNITS_GetX(pUnit), UNITS_GetY(pUnit), nB, nC);
    if (pUnit == GetPlayer(pTarget))
        sub_00000001402F1020(reinterpret_cast<Unit*>(pUnit), 0xAF, STATLIST_UnitGetStatValue(pUnit, 0xAF, 0), reinterpret_cast<Unit*>(pUnit), 0);
}
