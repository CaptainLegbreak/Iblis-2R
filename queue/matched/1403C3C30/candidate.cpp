#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStateCount;                        // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2StatListStrc
{
    unsigned char unk0x00[0x1C];
    int dwFlags;                            // 0x01C
    unsigned char unk0x20[0xB34 - 0x20];
    unsigned int nStates1;                  // 0xB34
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    char unk0x10[0x78];
    D2StatListStrc* stats;                  // 0x88
    char unk0x90[0x94];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x38];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x55];
    uint8_t nDataSet;                       // 0x1BD
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

struct Record_14006CAE0
{
    char unk0x00[0x3D];
    uint8_t nFlags3D;                       // 0x3D
    char unk0x3E[0x1BE];
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001402CACE0(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001402CACE0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x0000000140283410
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0

inline D2UnitStrc* UNITS_GetRoomNext(D2UnitStrc* pUnit)
{
    return pUnit->pRoomNext;
}

inline uint8_t UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    return !pUnit ? (uint8_t)0 : pUnit->nDataSet;
}

inline bool HasState54(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStateCount > 54)
            {
                D2StatListStrc* pStatList = pUnit->stats;
                if (pStatList && pStatList->dwFlags < 0)
                    if (pStatList->nStates1 & 0x400000)
                        return true;
            }
            break;
        }
    }
    return 0;
}

inline bool IsDeadMonster(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    }
    return false;
}

inline D2UnitStrc* FindMonster(D2UnitStrc* pUnit, int nUnitId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    D2UnitStrc* pFound = nullptr;
    for (unsigned int i = 0; i < nRooms && !pFound; ++i)
    {
        D2_ASSERT(ppRoomList[i]);
        for (D2UnitStrc* p = ppRoomList[i]->pUnitFirst; p && !pFound; p = UNITS_GetRoomNext(p))
        {
            D2_ASSERT(p);
            if (p->dwUnitType == 1 && p->dwUnitId == nUnitId)
                pFound = p;
        }
    }
    return pFound;
}

// Finds a live monster by id in the rooms around a unit; returns it when it is within reach and may be used.
// 0x00000001403C3C30
D2UnitStrc* sub_00000001403C3C30(D2UnitStrc* pUnit, int nUnitId)
{
    D2UnitStrc* pMonster = FindMonster(pUnit, nUnitId);
    if (!pMonster)
        return nullptr;
    if ((unsigned int)sub_00000001402CACE0(pMonster, pUnit) > 50
        || UNITS_TestCollisionBetweenInteractingUnits(pUnit, pMonster, 0x804)
        || IsDeadMonster(pMonster)
        || HasState54(pMonster)
        || !(sub_000000014006CAE0(UNITS_GetDataSet(pUnit), pMonster->dwClassId)->nFlags3D & 2)
        || !(sub_000000014006CAE0(UNITS_GetDataSet(pUnit), pMonster->dwClassId)->nFlags3D & 1)
        || !(pMonster->dwFlags & 2))
        return nullptr;
    return pMonster;
}
