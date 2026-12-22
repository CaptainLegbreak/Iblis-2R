#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    int nStateId;                           // 0x20
    float fDelay;                           // 0x24
    char p28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* first;                  // 0xD0
    D2StatListStrc* second;                 // 0xD8
};
struct D2PlayerDataStrc
{
    unsigned int nMagic;                    // 0x00
    char p04[0x44];
    int nKillerId;                          // 0x48
};
struct D2InventoryNodeStrc
{
    char p00[0x2C];
    char szName[0x10];                      // 0x2C
};
struct D2PlayerExtraStrc
{
    char p00[0xF0];
    D2InventoryNodeStrc* pF0;               // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x4];
    D2PlayerExtraStrc* pPlayerData;         // 0x10
    char p18[0x70];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x1A8];
    void* pFreeList;                        // 0x1A8
};
struct Room;
#pragma pack(push, 1)
struct Message_8E
{
    unsigned char nId;                      // 0x00
    unsigned char nSubId;                   // 0x01
    int nKillerId;                          // 0x02
    int nUnitId;                            // 0x06
};
#pragma pack(pop)
void* AllocUnit(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, Room* pRoom, unsigned short nArg7, int nMode, int nArg9, void* pArg10);   // 0x00000001403767C0
// iblis: differs the same record under the type names this unit uses
void sub_00000001402819F0(D2UnitStrc* pUnit, const char* szName);   // 0x00000001402819F0
// iblis: differs the same record under the type names this unit uses
void sub_0000000140376600(D2UnitStrc* pUnit, void* pList);   // 0x0000000140376600
int sub_0000000140314400(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nSaveVersion, int nBytes, int nArg6, int* pUsed);   // 0x0000000140314400
int sub_0000000140314860(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nSaveVersion, int nBytes, int nArg6, int* pUsed);   // 0x0000000140314860
void sub_0000000140288B90(void* pPlayerData, int nUnitId);   // 0x0000000140288B90
// iblis: differs the same record under the type names this unit uses
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same record under the type names this unit uses
void sub_000000014035ED40(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x000000014035ED40
// iblis: differs the message goes through the callback's third argument, whose pointer type the sender does not know
void sub_0000000140378EF0(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140378EF0

struct Tables_1403A6650
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1403A6650* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline Tables_1403A6650* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < GetTables(GetVersion(pUnit))->nStates)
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
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_00000001402AA2B0(pUnit);
    }
}

inline D2InventoryNodeStrc* GetNode(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pF0;
    return nullptr;
}

inline void SetNode(D2UnitStrc* pUnit, D2InventoryNodeStrc* pNode)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    pUnit->pPlayerData->pF0 = pNode;
}

inline int GetUnitId(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void AddCorpse(D2UnitStrc* pOwner, int nUnitId)
{
    void* pData = sub_000000014027D6D0(pOwner);
    sub_0000000140288B90(pData, nUnitId);
}

inline void SendCorpse(D2GameStrc* pGame, int nKillerId, int nUnitId)
{
    Message_8E tMessage;
    tMessage.nId = 0x8E;
    tMessage.nSubId = 1;
    tMessage.nKillerId = nKillerId;
    tMessage.nUnitId = nUnitId;
    sub_0000000140378EF0(pGame, sub_000000014035ED40, &tMessage);
}

inline int Fail(int* pError, int nError)
{
    if (pError)
        *pError = nError;
    return 21;
}

inline int LoadItems(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char* pData, int nSaveVersion, int nBytes, int* pUsed)
{
    if (nSaveVersion == 71)
        return sub_0000000140314400(pGame, pUnit, pData, nSaveVersion, nBytes, 1, pUsed);
    if (nSaveVersion >= 72 && nSaveVersion <= 105)
        return sub_0000000140314860(pGame, pUnit, pData, nSaveVersion, nBytes, 1, pUsed);
    sub_0000000140BD1C10("SaveError", 4, "<>", 0, "Unsupported save version in inventory stream: %d (current=%d)", nSaveVersion, 105);
    return 1;
}

inline void SetKillerId(D2UnitStrc* pUnit, int nKillerId)
{
    D2PlayerDataStrc* pData = static_cast<D2PlayerDataStrc*>(sub_000000014027D6D0(pUnit));
    if (pData && pData->nMagic == 0x1020304)
        pData->nKillerId = nKillerId;
}

// Reads the list of a player's corpses from a save: for each one makes the dead player, gives it the owner's name and
// the items that follow in the stream, and tells every player whose it is. Moves *ppData past what it read.
// Returns 0, or 21 with the reason in *pError.
// 0x00000001403A6650
int sub_00000001403A6650(D2GameStrc* pGame, D2UnitStrc* pOwner, unsigned char** ppData, unsigned char* pEnd, int nSaveVersion, int* pError)
{
    unsigned char* pData = *ppData;
    D2InventoryNodeStrc* pNode = GetNode(pOwner);
    if (!pNode)
        return Fail(pError, 101);
    if (pData + 4 > pEnd)
        return Fail(pError, 102);
    if (*reinterpret_cast<unsigned short*>(pData) != 0x4D4A)
        return Fail(pError, 103);
    pData += 2;
    const unsigned short nCount = *reinterpret_cast<unsigned short*>(pData);
    pData += 2;
    if (nCount > 1)
        return Fail(pError, 104);
    for (int i = 0; i < nCount; ++i)
    {
        pData += 12;
        if (pData > pEnd)
            return Fail(pError, 105);
        D2UnitStrc* pUnit = static_cast<D2UnitStrc*>(AllocUnit(0, pOwner->dwClassId, 0, 0, pGame, nullptr, 1, 17, 0, nullptr));
        if (!pUnit)
            return Fail(pError, 106);
        pUnit->dwFlagEx &= ~4u;
        pUnit->dwFlagEx |= 2;
        SetNode(pUnit, pNode);
        sub_00000001402819F0(pUnit, pNode->szName);
        sub_0000000140376600(pUnit, &pGame->pFreeList);
        EnableState(pUnit, 7);
        pUnit->dwFlagEx &= ~0x10u;
        SetKillerId(pUnit, GetUnitId(pOwner));
        const int nBytes = static_cast<int>(pEnd - pData);
        int nUsed = 0;
        int nResult = LoadItems(pGame, pUnit, pData, nSaveVersion, nBytes, &nUsed);
        if (nResult)
            return Fail(pError, nResult);
        pData += nUsed;
        AddCorpse(pOwner, GetUnitId(pUnit));
        SendCorpse(pGame, GetUnitId(pOwner), GetUnitId(pUnit));
    }
    *ppData = pData;
    return 0;
}
