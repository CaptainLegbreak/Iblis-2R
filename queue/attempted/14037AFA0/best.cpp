// SUNITINACTIVE_RestoreInactiveUnits: when a room wakes up, brings back its sleeping monsters, items and other units,
// and restarts shrines and regenerating objects where they left off.
// After Iblis-Codex's SUNITINACTIVE_RestoreInactiveUnits (Source/D2Game/UNIT/SUnitInactive.cpp).
#include "D2Assert.h"
#include <cstring>

struct Game;
struct Unit;
struct HeapInit_1407D0100;
struct IAllocator_415AEB00;
struct InactiveItem_14037AD50;
struct D2TxtRecord_000000014029C050;

struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x60];
    D2DrlgCoordsStrc coords;                // 0x80
};
struct D2ObjectsTxt
{
    char unk0x000[0x127];
    unsigned char nSubClass;                // 0x127
    char unk0x128[0xC];
    int dwParm0;                            // 0x134
    char unk0x138[0x4];
    unsigned char nParm13C;                 // 0x13C
};
struct D2ShrinesTxt
{
    char unk0x00[0x1C];
};
struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
    unsigned char InteractType;             // 0x08
    char unk0x09[0x7];
    D2ShrinesTxt* pShrineTxt;               // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2ObjectDataStrc* pObjectData;          // 0x010
    char unk0x018[0xB0];
    unsigned char bSparkChest;              // 0x0C8
    char unk0x0C9[0x4F];
    int dwDropItemCode;                     // 0x118
    char unk0x11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x69];
    int frame;                              // 0x0170
    char unk0x0174[0x3C];
    struct D2InactiveUnitListStrc** pInactiveUnitList;   // 0x01B0
    char unk0x01B8[0x3478];
    D2UnitStrc* pTileList;                  // 0x3630
};
struct D2InactiveItemNodeStrc
{
    D2InactiveItemNodeStrc* pNext;          // 0x00
    int nFrame;                             // 0x08
};
struct D2InactiveUnitNodeStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nUnitType;                          // 0x08
    int nClassId;                           // 0x0C
    int nMode;                              // 0x10
    int nGameFrame;                         // 0x14
    int nUnitFlags;                         // 0x18
    int nUnitFlagsEx;                       // 0x1C
    int nUnitId;                            // 0x20
    unsigned short nFrame;                  // 0x24
    char unk0x26[0x2];
    unsigned char nInteractType;            // 0x28
    char unk0x29[0x3];
    int nDropItemCode;                      // 0x2C
    D2InactiveUnitNodeStrc* pNext;          // 0x30
};
struct D2InactiveUnitListStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    D2InactiveItemNodeStrc* pInactiveItems; // 0x08
    void* pInactiveMonsters;                // 0x10
    D2InactiveUnitNodeStrc* pInactiveUnits; // 0x18
    D2InactiveUnitListStrc* pNext;          // 0x20
};
struct D2DataTablesStrc
{
    char unk0x0000[0x19E8];
    D2ShrinesTxt* pShrinesTxt;              // 0x19E8
    unsigned long long nShrinesTxtRecordCount;   // 0x19F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct Allocator_14037AFA0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x00000001402593D0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
D2ObjectsTxt* sub_000000014029C050(unsigned char nVersion, unsigned int nIndex);   // 0x000000014029C050
void EVENT_SetEvent(D2GameStrc* game, D2UnitStrc* unit, int type, unsigned int frame, int param, int extra, int flags);   // 0x0000000140336780
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void SUNIT_Restore(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403777D0
D2UnitStrc* SUNIT_CreatePresetUnit(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nUnitType, int nClassId, int nX, int nY, int nMode, int nUnitFlags, short nMonsterArg);   // 0x00000001403780F0
D2UnitStrc* sub_000000014037AD50(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const InactiveItem_14037AD50* pInactive);   // 0x000000014037AD50
void sub_000000014037D090(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom);   // 0x000000014037D090
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

inline void FOG_Free(void* pMemory)
{
    sub_00000001407D0100();
    reinterpret_cast<Allocator_14037AFA0*>((char*)&allocator)->Free(pMemory);
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
    {
        memset(pCoords, 0, 0x10);
        return;
    }
    memcpy(pCoords, &pRoom->coords, 0x10);
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2UnitStrc** ppBucket = nUnitType == 5 ? &pGame->pTileList : sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

inline D2ObjectDataStrc* UNITS_GetObjectData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pObjectData;
}

inline int UNITS_IsShrine(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 2 && pUnit->pObjectData->pObjectTxt->nSubClass & 1;
}

inline D2ShrinesTxt* DATATBLS_GetShrinesTxtRecord(unsigned char nVersion, unsigned int nShrineId)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    D2_ASSERT(nShrineId < pTables->nShrinesTxtRecordCount);
    return &pTables->pShrinesTxt[nShrineId];
}

inline int OBJECTS_GetModeForCharges(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nCharges)
{
    D2ObjectsTxt* pObjectsTxtRecord = sub_000000014029C050(pGame->nItemsTxtVersion, pUnit->dwClassId);
    int nMode = 0;
    if (nCharges <= (pObjectsTxtRecord->nParm13C & 0x7F))
        nMode = (nCharges == 0) + 1;
    return nMode;
}

inline void SUNITINACTIVE_TakeInactiveListNode(D2InactiveUnitNodeStrc** ppUnitNode, D2InactiveItemNodeStrc** ppItemNode, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    *ppUnitNode = nullptr;
    *ppItemNode = nullptr;
    const int nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);

    D2InactiveUnitListStrc* pPrevious = nullptr;
    for (D2InactiveUnitListStrc* pList = pGame->pInactiveUnitList[nAct]; pList; pList = pList->pNext)
    {
        if (tCoords.nSubtileX > pList->nX)
            return;

        if (tCoords.nSubtileX == pList->nX && tCoords.nSubtileY == pList->nY)
        {
            if (pPrevious)
                pPrevious->pNext = pList->pNext;
            else
                pGame->pInactiveUnitList[nAct] = pList->pNext;

            *ppUnitNode = pList->pInactiveUnits;
            *ppItemNode = pList->pInactiveItems;
            FOG_Free(pList);
            return;
        }
        pPrevious = pList;
    }
}

inline void SUNITINACTIVE_RestoreInactiveItems(D2ActiveRoomStrc* pRoom, D2GameStrc* pGame, D2InactiveItemNodeStrc* pItemNode)
{
    while (pItemNode)
    {
        D2InactiveItemNodeStrc* pNext = pItemNode->pNext;
        if (!pItemNode->nFrame || pGame->frame <= pItemNode->nFrame)
            sub_000000014037AD50(pGame, pRoom, reinterpret_cast<InactiveItem_14037AD50*>(pItemNode));
        FOG_Free(pItemNode);
        pItemNode = pNext;
    }
}

// 0x000000014037AFA0
void SUNITINACTIVE_RestoreInactiveUnits(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    sub_000000014037D090(pGame, pRoom);
    D2InactiveUnitNodeStrc* pNext = nullptr;
    D2InactiveItemNodeStrc* pItems = nullptr;
    SUNITINACTIVE_TakeInactiveListNode(&pNext, &pItems, pGame, pRoom);
    SUNITINACTIVE_RestoreInactiveItems(pRoom, pGame, pItems);
    while (pNext)
    {
        D2InactiveUnitNodeStrc* pNode = pNext;
        pNext = pNode->pNext;
        const int nType = pNode->nUnitType;
        const int nMode = pNode->nMode;
        D2UnitStrc* pUnit = nullptr;
        if (pNode->nUnitFlagsEx & 0x100)
        {
            pUnit = SUNIT_GetServerUnit(pGame, nType, pNode->nUnitId);
            if (pUnit)
            {
                SUNIT_Restore(pGame, pUnit, pRoom, pNode->nX, pNode->nY);
                pUnit->dwFlagEx |= 0x10;
                switch (nType)
                {
                case 0:
                    D2_ASSERT(pNode->nMode == 17);
                    UNITS_ChangeAnimMode(pUnit, 17);
                    break;
                case 2:
                    UNITS_GetObjectData(pUnit)->InteractType = pNode->nInteractType;
                    break;
                }
            }
        }
        else
        {
            if (nType != 1)
                pUnit = SUNIT_CreatePresetUnit(pGame, pRoom, nType, pNode->nClassId, pNode->nX, pNode->nY, nMode, 0, 0);

            switch (nType)
            {
            case 2:
            {
                D2_ASSERT(pUnit);
                D2ObjectsTxt* pObjectsTxtRecord = sub_000000014029C050(pGame->nItemsTxtVersion, pUnit->dwClassId);
                if (UNITS_IsShrine(pUnit) && pNode->nGameFrame)
                {
                    int nFrame = (unsigned short)pNode->nUnitId << 16 | pNode->nFrame;
                    if (nFrame > 0)
                    {
                        EVENT_SetEvent(pGame, pUnit, 5, nFrame > pGame->frame ? nFrame : pGame->frame + 1, 0, 0, 0);
                    }
                    UNITS_GetObjectData(pUnit)->InteractType = pNode->nInteractType;
                    D2ShrinesTxt* pShrinesTxtRecord = DATATBLS_GetShrinesTxtRecord(pGame->nItemsTxtVersion, pNode->nInteractType);
                    UNITS_GetObjectData(pUnit)->pShrineTxt = pShrinesTxtRecord;
                }
                else if (pObjectsTxtRecord->nSubClass & 0x20)
                {
                    const unsigned char nMaximum = 2 * pObjectsTxtRecord->nParm13C;
                    if (pNode->nInteractType < nMaximum)
                    {
                        const int nPeriod = pObjectsTxtRecord->dwParm0;
                        D2_ASSERT(nPeriod);
                        unsigned char nCharges;
                        if (pNode->nGameFrame < pGame->frame + nPeriod)
                        {
                            const int nSteps = (pGame->frame - pNode->nGameFrame) / nPeriod;
                            nCharges = (unsigned char)(nSteps < 1 ? nSteps : 1) + pNode->nInteractType;
                            if (nCharges > nMaximum)
                                nCharges = nMaximum;
                            UNITS_ChangeAnimMode(pUnit, OBJECTS_GetModeForCharges(pGame, pUnit, nCharges));
                        }
                        else
                        {
                            nCharges = pNode->nInteractType;
                        }
                        UNITS_GetObjectData(pUnit)->InteractType = nCharges;
                        if (nCharges < nMaximum && nMaximum - nCharges > 0)
                        {
                            int nOffset = nPeriod;
                            int nRemaining = nMaximum - nCharges;
                            do
                            {
                                EVENT_SetEvent(pGame, pUnit, 2, nOffset + pGame->frame, 0, 0, 0);
                                nOffset += nPeriod;
                                --nRemaining;
                            } while (nRemaining);
                        }
                    }
                }
                else
                {
                    UNITS_GetObjectData(pUnit)->InteractType = pNode->nInteractType;
                    pUnit->bSparkChest = (unsigned char)pNode->nFrame;
                    if (pNode->nDropItemCode)
                        pUnit->dwDropItemCode = pNode->nDropItemCode;
                }
                break;
            }
            }
        }
        FOG_Free(pNode);
    }
}
