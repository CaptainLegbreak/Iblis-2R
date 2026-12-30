#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct StatList;
struct StatRecord;
struct Target_140313930
{
    int nId;                                // 0x00
};
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void Send(int nId, StringRange_140313930* pRange);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct D2PlayerDataStrc
{
    char szName[16];                        // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* stats;                        // 0x088
    char unk0x090[0xD8 - 0x90];
    void* pUnkD8;                           // 0x0D8
    char unk0x0E0[0x1BD - 0xE0];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2ClientStrc
{
    char unk0x000[0x18];
    unsigned long long nAccountId;          // 0x018
    void* p20;              // 0x020
    char unk0x028[0x572 - 0x28];
    unsigned short nUnk572;                 // 0x572
    unsigned int dwClanTag;                 // 0x574
    char szClanName[32];                    // 0x578
};
#pragma pack(push, 1)
struct D2GSPacketSrv5B
{
    unsigned char nHeader;                  // 0x00
    unsigned short nSize;                   // 0x01
    unsigned long long nAccountId;          // 0x03
    int nUnitId;                            // 0x0B
    unsigned char nClassId;                 // 0x0F
    char szName[61];                        // 0x10
    unsigned short nLevel;                  // 0x4D
    unsigned short nPartyId;                // 0x4F
    unsigned short nUnk51;                  // 0x51
    unsigned short nUnk53;                  // 0x53
    unsigned short nUnk55;                  // 0x55
    unsigned long long nUnk57;              // 0x57
    char aStrings[0x100];                   // 0x5F
};
#pragma pack(pop)

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
unsigned short sub_00000001403330E0(void* context, D2UnitStrc* player);   // 0x00000001403330E0
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void sub_000000014031A370(Target_140313930* pClient, D2UnitStrc* pPlayer);   // 0x000000014031A370

__forceinline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
__forceinline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
__forceinline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}
__forceinline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
__forceinline void CopyString_1403114B0(char* pDest, const char* pSource, unsigned long long nSize)
{
    const unsigned long long nMax = nSize - 1;
    const unsigned long long nWanted = strlen(pSource);
    const unsigned long long nLength = nWanted < nMax ? nWanted : nMax;
    memcpy(pDest, pSource, nLength);
    pDest[nLength] = 0;
}
__forceinline void D2GAME_PACKETS_Send(Target_140313930* pTarget, const void* pPacket, int nSize)
{
    if (!pTarget)
        return;
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

// Tells a client that a player joined: the player's name, class, level and party, and the clan tag and name behind them.
// 0x00000001403114B0
void sub_00000001403114B0(Target_140313930* pTarget, D2UnitStrc* pPlayer, D2ClientStrc* pClient)
{
    const char* szName = UNITS_GetPlayerData(pPlayer)->szName;
    D2GSPacketSrv5B tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    tPacket.nHeader = 0x5B;
    tPacket.nAccountId = pClient->nAccountId;
    tPacket.nUnitId = pPlayer->dwUnitId;
    tPacket.nClassId = (unsigned char)UNITS_GetClassId(pPlayer);
    tPacket.nLevel = (unsigned short)STATLIST_GetUnitStat(pPlayer, 12, 0);
    tPacket.nPartyId = SUNIT_GetPartyId(pPlayer);
    tPacket.nUnk51 = 0;
    tPacket.nUnk53 = 0;
    tPacket.nUnk55 = pClient->nUnk572;
    tPacket.nUnk57 = (unsigned long long)pClient->p20;
    CopyString_1403114B0(tPacket.szName, szName, sizeof(tPacket.szName));
    char* pString = tPacket.aStrings;
    *(unsigned int*)pString = pClient->dwClanTag;
    pString += strlen(pString) + 1;
    CopyString_1403114B0(pString, pClient->szClanName, 28);
    pString += strlen(pString) + 1;
    const long long nSize = (pString - tPacket.aStrings) + 0x5F;
    tPacket.nSize = (unsigned short)nSize;
    D2GAME_PACKETS_Send(pTarget, &tPacket, (int)nSize);
    if (pPlayer->dwUnitType == 0)
        sub_000000014031A370(pTarget, pPlayer);
}
