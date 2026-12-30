#include "D2Assert.h"
#include <string.h>

struct StatRecord;
struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemFormat;              // 0x0106
    char unk0x0107[0x2230 - 0x107];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct Target_140313930
{
    int nId;                                // 0x000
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

struct StatList
{
    char unk0x000[0x1C];
    int flags;                              // 0x01C
    int nState;                             // 0x020
    char unk0x024[0x44];
    StatList* previous;                     // 0x068
    char unk0x070[0x20];
    StatList* last;                         // 0x090
    StatList* lastDynamic;                  // 0x098
    char unk0x0A0[0xA50];
    unsigned int aBits[16];                 // 0xAF0
};
struct D2PlayerDataStrc
{
    char szName[0x40];                      // 0x00
};
struct Owner_140313600
{
    char unk0x00[8];
    int nUnitId;                            // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* stats;                        // 0x088
    char unk0x090[0xD0 - 0x90];
    Owner_140313600* pUnkD0;                // 0x0D0: the player who made the object
    char unk0x0D8[0x158 - 0xD8];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    unsigned char nItemsTxtVersion;         // 0x1BD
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
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

#pragma pack(push, 1)
struct D2GSPacketSrv82
{
    unsigned char nHeader;                  // 0x00
    int nOwnerId;                           // 0x01
    char szOwnerName[0x3D];                 // 0x05
    int nObjectId;                          // 0x42
    int n46;                                // 0x46
    unsigned char n4A;                      // 0x4A
    unsigned short n4B;                     // 0x4B
    unsigned short n4D;                     // 0x4D
    unsigned char n4F;                      // 0x4F
};
#pragma pack(pop)

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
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
__forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    }
    return nullptr;
}

// The bit masks as the link knew them, so that their values end up in the code.
static const int g_aMasks[32] = {
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000,
    0x10000000, 0x20000000, 0x40000000, static_cast<int>(0x80000000),
};
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int STATLIST_CheckState(D2UnitStrc* pUnit, int nState)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    if (!(pStats->flags & 0x80000000))
        return 0;
    if (nState < 0 || nState >= 0x1FF)
        return 0;
    return pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
}
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    return STATLIST_CheckState(pUnit, nState);
}
__forceinline StatList* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (!(pStats->flags & 0x80000000))
        return nullptr;
    for (StatList* pList = pStats->last; pList; pList = pList->previous)
    {
        if (pList->nState == nState)
            return pList;
    }
    for (StatList* pList = pStats->lastDynamic; pList; pList = pList->previous)
    {
        if (pList->nState == nState)
            return pList;
    }
    return nullptr;
}
__forceinline int STATLIST_GetStatValue(StatList* pStats, unsigned char nVersion, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pStats, (nStat << 16) + nLayer, pRecord);
}
__forceinline void CopyName_140313600(char* szDest, const char* szSource, int nSize)
{
    const unsigned long long nMax = nSize - 1;
    const unsigned long long nLength = strlen(szSource);
    const unsigned long long nCopy = nLength < nMax ? nLength : nMax;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}
__forceinline int GetOwnerId_140313600(D2UnitStrc* pObject)
{
    if (pObject->pUnkD0)
        return pObject->pUnkD0->nUnitId;
    return -1;
}
__forceinline const char* PLAYER_GetName(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData->szName;
}
__forceinline void D2GAME_PACKETS_Send(Target_140313930* pTarget, const void* pPacket, int nSize)
{
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

struct S1 { int n; }; struct S8 { int n; int m; }; enum E1 { E1_A };
// Tells a client who made a portal and where it leads.
// 0x0000000140313600
void sub_0000000140313600(D2GameStrc* pGame, Target_140313930* pClient, int nObjectId, S1 n46, unsigned char n4A, unsigned short n4B, unsigned short n4D)
{
    D2GSPacketSrv82 tPacket = {};
    tPacket.nHeader = 0x82;
    D2UnitStrc* pObject = SUNIT_GetServerUnit(pGame, 2, nObjectId);
    tPacket.szOwnerName[0] = 0;
    if (!pObject)
        return;
    D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, 0, GetOwnerId_140313600(pObject));
    if (!pOwner)
        return;
    CopyName_140313600(tPacket.szOwnerName, PLAYER_GetName(pOwner), sizeof(tPacket.szOwnerName));
    tPacket.nOwnerId = pOwner->dwUnitId;
    tPacket.n4A = n4A;
    tPacket.n4B = n4B;
    tPacket.n4D = n4D;
    tPacket.nObjectId = nObjectId;
    tPacket.n46 = n46.n;
    if (STATES_CheckState(pOwner, 220))
    {
        tPacket.n4F = 0;
        StatList* pStats = STATLIST_GetStatListFromUnitAndState(pOwner, 220);
        if (pStats)
            tPacket.n4F = (unsigned char)STATLIST_GetStatValue(pStats, pGame->nItemFormat, 364, 0);
    }
    if (pClient)
        D2GAME_PACKETS_Send(pClient, &tPacket, sizeof(tPacket));
}
