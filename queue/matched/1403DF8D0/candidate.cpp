// Takes a free slot of a level's portal list for a new portal between two rooms of the same level: slots whose
// missile is gone are freed first; when the portal is made the slot records its id, otherwise a refused slot is erased.
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x158 - 0x0C];
    D2UnitStrc* pListNext;                  // 0x158
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};

struct PortalSlot_1403DF8D0
{
    int nType = -1;                         // 0x00
    short nX = -1;                          // 0x04
    unsigned int nUnitId = 0xFFFFFFFF;      // 0x08
    int nValue = 1;                         // 0x0C

    PortalSlot_1403DF8D0() {}
};
struct PortalList_1403DF8D0
{
    char unk0x000[0x2F8];
    PortalSlot_1403DF8D0* pSlots;           // 0x2F8
    unsigned long long nSlots;              // 0x300
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x1D0 - 0x107];
    PortalList_1403DF8D0* pLevelPortals[1]; // 0x1D0
    char unk0x1D8[0x2230 - 0x1D8];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DataTablesStrc
{
    char _unk0x00[0x1488];
    int nLevelsRecords;                     // 0x1488
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)

// Its body in view (non-original): the link knew which registers it leaves alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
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
__declspec(noalias) unsigned int sub_00000001403DEE80(D2GameStrc* pGame, int nLevelId, void* pArg3, int nArg4, int nArg5, int nValue, bool* pFailed);   // 0x00000001403DEE80

// The helpers defined inline have no call here: the link inlined them.
__forceinline int GetLevelCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nLevelsRecords;
}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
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

// 0x00000001403DF8D0
bool sub_00000001403DF8D0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc* pTargetRoom, void* pArg4, int nArg5, int nArg6)
{
    if (!pRoom || !pTargetRoom)
        return false;

    const int nLevelId = pRoom->data->level->id;
    if (nLevelId <= 0 || nLevelId >= GetLevelCount(pGame->nItemsTxtVersion))
        return false;

    PortalList_1403DF8D0* pList = pGame->pLevelPortals[nLevelId];
    if (!pList || pList->nSlots < 1)
        return false;

    const int nTargetLevelId = pTargetRoom->data->level->id;
    if (nTargetLevelId <= 0 || nTargetLevelId >= GetLevelCount(pGame->nItemsTxtVersion) || nLevelId != nTargetLevelId)
        return false;

    PortalSlot_1403DF8D0* pFree = nullptr;
    PortalSlot_1403DF8D0* pEnd = pList->pSlots + pList->nSlots;
    for (PortalSlot_1403DF8D0* pSlot = pList->pSlots; pSlot != pEnd; ++pSlot)
    {
        if (pSlot->nType == 3)
        {
            if (SUNIT_GetServerUnit(pGame, 3, pSlot->nUnitId))
                continue;

            const short nX = pSlot->nX;
            const int nValue = pSlot->nValue;
            *pSlot = PortalSlot_1403DF8D0();
            pSlot->nType = 1;
            pSlot->nX = nX;
            pSlot->nValue = nValue;
        }

        if (!pFree)
            pFree = pSlot;
    }

    if (!pFree)
        return false;

    bool bFailed = true;
    const unsigned int nUnitId = sub_00000001403DEE80(pGame, nLevelId, pArg4, nArg5, nArg6, pFree->nValue, &bFailed);
    if (nUnitId != 0xFFFFFFFF)
    {
        const short nX = pFree->nX;
        const int nValue = pFree->nValue;
        *pFree = PortalSlot_1403DF8D0();
        pFree->nUnitId = nUnitId;
        pFree->nType = 3;
        pFree->nX = nX;
        pFree->nValue = nValue;
        return true;
    }

    if (!bFailed)
    {
        PortalSlot_1403DF8D0* pNext = pFree + 1;
        memcpy(pFree, pNext, (pList->pSlots + pList->nSlots - pNext) * sizeof(PortalSlot_1403DF8D0));
        --pList->nSlots;
    }
    return false;
}
