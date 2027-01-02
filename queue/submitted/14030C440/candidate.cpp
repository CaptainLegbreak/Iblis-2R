#include "D2Assert.h"

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C: negative when it is a unit's own list
    int nState;                             // 0x20
};
struct Cooldowns_14029CF50;
struct D2PlayerDataStrc
{
    char unk0x000[0x220];
    int tCooldowns;                         // 0x220
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
float sub_000000014029CF50(Cooldowns_14029CF50* pThis, unsigned char nKind);   // 0x000000014029CF50
// iblis: differs the same object, seen through the types this unit names
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object, seen through the types this unit names
struct StatListStrc_14020D7D0;
StatListStrc_14020D7D0* FOG_AllocPool(int nFlags, int nExpiry, int nUnitType, int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pList);   // 0x000000014020D610
// iblis: differs the same object, seen through the types this unit names
void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

#pragma pack(push, 1)
struct Packet_14030C440
{
    unsigned char nId;                      // 0x00
    unsigned int nState;                    // 0x01
    int nOn;                                // 0x05
    unsigned int nParam;                    // 0x09
};
#pragma pack(pop)

inline Cooldowns_14029CF50* PLAYER_GetCooldowns(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pData = pPlayer->pPlayerData;
    if (!pData)
        return nullptr;
    return reinterpret_cast<Cooldowns_14029CF50*>(&pData->tCooldowns);
}

// Client packet: switches one of three states on the player on or off, once its cooldown is over.
// 0x000000014030C440
int sub_000000014030C440(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_14030C440* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14030C440));
    // non-original: read through a reference, which is what gives the copy its stack cookie.
    const Packet_14030C440 tCopy = *pPacket;
    const Packet_14030C440& tPacket = tCopy;
    Cooldowns_14029CF50* pCooldowns = PLAYER_GetCooldowns(pPlayer);
    if (!pCooldowns)
        return 1;
    unsigned char nKind;
    switch (tPacket.nState)
    {
    case 218:
        nKind = 1;
        break;
    case 219:
        nKind = 0;
        break;
    case 220:
        nKind = 2;
        if (tPacket.nParam > 1)
            return 3;
        break;
    default:
        return 3;
    }
    if (sub_000000014029CF50(pCooldowns, nKind) < 1.0f)
        return 1;
    D2StatListStrc* pList = sub_000000014020EC20(pPlayer, tPacket.nState);
    if (tPacket.nOn)
    {
        if (!pList)
        {
            pList = reinterpret_cast<D2StatListStrc*>(FOG_AllocPool(0, 0, 0, pPlayer->dwUnitId));
            if (pList)
                pList->nState = tPacket.nState;
            Merge(pPlayer, pList, 1);
        }
        if (pList)
            STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 364, tPacket.nParam, 0);
    }
    else if (pList)
    {
        sub_000000014020D2B0(pPlayer->nItemsTxtVersion, pList);
        if (pList->dwFlags >= 0)
            STATLIST_FreeStatList(pGame->nItemsTxtVersion, pList);
    }
    STATLIST_ToggleState(pPlayer, tPacket.nState, tPacket.nOn);
    return 0;
}
