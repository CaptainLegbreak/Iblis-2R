#include "D2Assert.h"

struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int nFlags;                             // 0x01C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x124 - 0x90];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nVersion;                 // 0x1BD
};
struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};
struct D2GameStrc
{
    char unk0x000[0x1A8];
    D2SeedStrc tSeed;                       // 0x1A8
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140180910
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x48 - 4];
    int nOwnerId;                           // 0x48
};
#pragma pack(push, 1)
// Tells the players whose body a new body is.
struct CorpsePacket_1402CC510
{
    unsigned char nCommand;                 // 0x00
    unsigned char bAssign;                  // 0x01
    int nOwnerId;                           // 0x02
    int nCorpseId;                          // 0x06
};
#pragma pack(pop)
struct Unit;
struct Seeded_14032B0D0;
struct List_140241C60;

void* sub_000000014032B170(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170
void sub_000000014023AA50(Unit* pUnit, const char* szName);   // 0x000000014023AA50
void sub_000000014032B0D0(Seeded_14032B0D0* pUnit, D2SeedStrc* pParentSeed);   // 0x000000014032B0D0
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the types this unit uses
int PLRSAVE_ReadLegacyItems(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nVersion, int nSize, int bCorpse, int* pRead);   // 0x00000001402CB420
int PLRSAVE2_ReadPetSection(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nVersion, int nSize, int bCorpse, int* pRead);   // 0x00000001402CB880
void sub_0000000140241C60(List_140241C60* pList, int nValue);   // 0x0000000140241C60
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void sub_000000014032D800(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x000000014032D800
void sub_0000000140313AF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x0000000140313AF0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xAF0);
}
inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
__forceinline void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    D2_ASSERT(pUnit);
    if (bSet)
        pUnit->dwFlagEx |= dwFlag;
    else
        pUnit->dwFlagEx &= ~dwFlag;
}
__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < DATATBLS_GetDataTables(GetVersion(pUnit))->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->nVersion;
                const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_0000000140262540(pUnit);
    }
}
inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || UNITS_GetUnitType(pPlayer) != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}
inline void PLAYERS_SetClient(D2UnitStrc* pPlayer, D2ClientStrc* pClient)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(UNITS_GetUnitType(pPlayer) == 0);
    pPlayer->pPlayerData->pClient = pClient;
}
inline const char* CLIENTS_GetName(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    return reinterpret_cast<const char*>(pClient) + 0x2C;
}
inline void INVENTORY_SetOwnerId(D2InventoryStrc* pInventory, int nOwnerId)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    pInventory->nOwnerId = nOwnerId;
}

inline int ReadItems(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, unsigned int nVersion, int nSize, int bCorpse, int* pRead)
{
    int nResult = 1;
    if (nVersion == 0x47)
        nResult = PLRSAVE_ReadLegacyItems(pGame, pUnit, pData, nVersion, nSize, bCorpse, pRead);
    else if (nVersion >= 0x48 && nVersion <= 0x69)
        nResult = PLRSAVE2_ReadPetSection(pGame, pUnit, pData, nVersion, nSize, bCorpse, pRead);
    return nResult;
}
inline void SendCorpse(D2GameStrc* pGame, int nOwnerId, int nCorpseId, int bAssign)
{
    CorpsePacket_1402CC510 tPacket;
    tPacket.nCommand = 0x8E;
    tPacket.nOwnerId = nOwnerId;
    tPacket.nCorpseId = nCorpseId;
    tPacket.bAssign = (unsigned char)bAssign;
    sub_000000014032D800(pGame, sub_0000000140313AF0, &tPacket);
}

// Makes a player's body again from a save: a dead player under the same name, with the items that lay on it.
// 0x00000001402CC510
int sub_00000001402CC510(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char* pData, unsigned int nVersion, int nSize, int* pRead)
{
    int nTotal = 0;
    *pRead = 0;
    nTotal += 12;
    pData += 12;
    nSize -= 12;
    D2UnitStrc* pCorpse = static_cast<D2UnitStrc*>(sub_000000014032B170(0, UNITS_GetClassId(pPlayer), 0, 0, pGame, nullptr, 1, 17, 0, nullptr));
    if (!pCorpse)
        return 8;
    pCorpse->dwFlagEx &= ~4u;
    pCorpse->dwFlagEx |= 2;
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    PLAYERS_SetClient(pCorpse, pClient);
    sub_000000014023AA50((Unit*)pCorpse, CLIENTS_GetName(pClient));
    sub_000000014032B0D0((Seeded_14032B0D0*)pCorpse, &pGame->tSeed);
    EnableState(pCorpse, 7);
    pCorpse->dwFlagEx &= ~0x10u;
    const unsigned int nPlayerId = UNITS_GetUnitId(pPlayer);
    INVENTORY_SetOwnerId(sub_0000000140236970(pCorpse), nPlayerId);
    int nRead = 0;
    const int nResult = ReadItems(pGame, pCorpse, pData, nVersion, nSize, 1, &nRead);
    if (nResult)
        return nResult;
    nTotal += nRead;
    const unsigned int nCorpseId = UNITS_GetUnitId(pCorpse);
    D2InventoryStrc* pInventory = sub_0000000140236970(pPlayer);
    sub_0000000140241C60((List_140241C60*)pInventory, nCorpseId);
    SendCorpse(pGame, UNITS_GetUnitId(pPlayer), UNITS_GetUnitId(pCorpse), 1);
    *pRead = nTotal;
    return 0;
}
