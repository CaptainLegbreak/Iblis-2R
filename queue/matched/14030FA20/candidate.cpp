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
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2DynamicPathStrc
{
    char p00[0x34];
    int nUnk34;                             // 0x34
};
struct D2PlayerDataStrc
{
    unsigned int nMagic;                    // 0x00
    char p04[0x44];
    int nKillerId;                          // 0x48
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x2C];
    D2DynamicPathStrc* path;                // 0x38
    char p40[0x48];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x1C];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x8];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc;
struct D2ActiveRoomStrc;
struct Coord
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct Coord_14028D970
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
#pragma pack(push, 1)
struct Message_8E
{
    unsigned char nId;                      // 0x00
    unsigned char nSubId;                   // 0x01
    int nKillerId;                          // 0x02
    int nUnitId;                            // 0x06
};
#pragma pack(pop)
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, Coord* pCoord, Coord* pOut, int nSize, unsigned int nMask, unsigned int nMask2, int nArg7, int nArg8, int nArg9);   // 0x00000001402ACDB0
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
int sub_000000014028D970(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, Coord_14028D970 tTile);   // 0x000000014028D970
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
// iblis: differs the same record under the type names this unit uses
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
// iblis: differs the same record under the type names this unit uses
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same record under the type names this unit uses
void sub_000000014035ED40(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x000000014035ED40
// iblis: differs the message goes through the callback's third argument, whose pointer type the sender does not know
void sub_0000000140378EF0(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140378EF0

struct Tables_14030FA20
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_14030FA20* pDataTables;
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

__forceinline Tables_14030FA20* GetTables(unsigned char nVersion)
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->path;
}

inline int GetKiller(D2UnitStrc* pUnit)
{
    D2PlayerDataStrc* pData = static_cast<D2PlayerDataStrc*>(sub_000000014027D6D0(pUnit));
    if (!pData)
        return -1;
    if (pData->nMagic != 0x1020304)
        return -1;
    return pData->nKillerId;
}

// Puts a player's body down at a place near pCoord, lying dead in state 7, and tells every player whose it is.
// 0x000000014030FA20
void sub_000000014030FA20(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nUnitId, Coord* pCoord)
{
    D2_ASSERT(pRoom);
    FreeCoordinatesImpl(pRoom, pCoord, nullptr, 2, 0x9C19, 0x9C19, 0, 50, 4);
    D2UnitStrc* pUnit = FindUnit(pGame, 0, nUnitId);
    if (!pUnit)
        return;
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    Coord_14028D970 tTile;
    tTile.nX = static_cast<unsigned short>(pCoord->x);
    tTile.nY = static_cast<unsigned short>(pCoord->y);
    sub_000000014028D970(pPath, pRoom, tTile);
    pPath->nUnk34 = 0;
    pUnit->dwFlagEx |= 2;
    UNITS_ChangeAnimMode(pUnit, 17);
    pUnit->dwFlagEx &= ~8u;
    EnableState(pUnit, 7);
    pUnit->dwFlagEx |= 0x10;
    RemoveEvents(pGame, pUnit, 3);
    RemoveEvents(pGame, pUnit, 4);
    RemoveEvents(pGame, pUnit, 6);
    const int nKillerId = GetKiller(pUnit);
    if (nKillerId != -1)
    {
        Message_8E tMessage;
        tMessage.nId = 0x8E;
        tMessage.nSubId = 1;
        tMessage.nKillerId = nKillerId;
        tMessage.nUnitId = nUnitId;
        sub_0000000140378EF0(pGame, sub_000000014035ED40, &tMessage);
    }
}
