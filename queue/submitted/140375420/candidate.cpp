#include "D2Assert.h"

struct D2UnitStrc;

struct PlayerData_140375420
{
    char unk0x00[0xF0];
    D2UnitStrc* pBound;                     // 0xF0
    int nOwnerId;                           // 0xF8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    PlayerData_140375420* pPlayerData;      // 0x010
    char unk0x018[0x158 - 0x18];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x2A8 - 0x168];
    D2UnitStrc* pBoundUnit;                 // 0x2A8, on the bound object
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};

// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    char unk0x02[0x6];
    unsigned char b08;                      // 0x08
    unsigned char b09;                      // 0x09
    unsigned char nMercAct;                 // 0x0A
    char unk0x0B[0x11];
};
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50

struct Inventory;
struct Obj_140284F60;
struct RefCount_0000000140847080;
struct Owner_1403BB730
{
    void* unk00;
    Obj_140284F60* pObject;                 // 0x08
    RefCount_0000000140847080* pControl;    // 0x10
};

// A townsperson's trade record.
struct NpcRecord
{
    short nNpc;                             // 0x00
    char p02[2];
    int nUnitGUID;                          // 0x04
    Inventory* pInventory;                  // 0x08
    char p10[0x20];
    int n30;                                // 0x30
    bool b34;                               // 0x34
    bool b35;                               // 0x35
    char p36[2];
    long long nTime;                        // 0x38
};

struct NpcUpdate
{
    long long nNow;                         // 0x00
    D2GameStrc** ppGame;                    // 0x08
    unsigned char* pAct;                    // 0x10
    int* pForce;                            // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014039F5D0(D2UnitStrc* pUnit, bool bValue);   // 0x000000014039F5D0
void sub_0000000140392C20(D2GameStrc* pGame, Inventory* pInventory);   // 0x0000000140392C20
Obj_140284F60* sub_00000001403BB730(Owner_1403BB730* pOwner);   // 0x00000001403BB730
void sub_00000001403BB820(D2UnitStrc* pUnit, NpcRecord* pRecord);   // 0x00000001403BB820
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

// Counts the players near the unit that are bound to it.
__forceinline unsigned long long CountBound_140375420(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        D2UnitStrc* p = pNear->pUnitFirst;
        while (p)
        {
            if (p->dwUnitType == 0)
            {
                PlayerData_140375420* pPlayerData = p->pPlayerData;
                PlayerData_140375420*& pData = pPlayerData;
                if (pData->pBound && pData->pBound->pBoundUnit == p)
                {
                    int nId = -1;
                    // Inferred: an empty loop here keeps the image's register for the walked unit.
                    for (int nOnce = 1; nOnce; --nOnce) {}
                    if (pUnit)
                        nId = pUnit->dwUnitId;
                    if (pData->nOwnerId == nId)
                        ++nCount;
                }
            }
            p = p->pRoomNext;
        }
    }
    return nCount;
}


inline Row* SUNITNPC_GetTableEntry(short nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43; ++i)
    {
        if (pEntry)
            break;
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[static_cast<unsigned int>(i)];
    }
    return pEntry;
}

// Per-record update of the townspeople: once no player near is trading with one, its trade inventory is cleared;
// otherwise the record is marked for a refresh when forced or after four minutes.
// 0x0000000140375420
void sub_0000000140375420(NpcUpdate* pUpdate, NpcRecord* pRecord)
{
    Row* pEntry = SUNITNPC_GetTableEntry(pRecord->nNpc);
    if (!pEntry || pEntry->nMercAct != *pUpdate->pAct)
        return;
    if (!pEntry->b09 && !pEntry->b08)
        return;
    if (!pRecord->n30 || !pRecord->b34)
        return;

    D2UnitStrc* pUnit = FindUnit(*pUpdate->ppGame, 1, pRecord->nUnitGUID);
    if (*pUpdate->pForce && pUnit)
    {
        if (!CountBound_140375420(pUnit))
        {
            sub_000000014039F5D0(pUnit, false);
            sub_0000000140392C20(*pUpdate->ppGame, pRecord->pInventory);
            sub_00000001403BB730(reinterpret_cast<Owner_1403BB730*>(pRecord));
            pRecord->b34 = false;
            pRecord->nTime = 0;
            sub_00000001403BB820(pUnit, pRecord);
            return;
        }
    }
    if (*pUpdate->pForce || pUpdate->nNow > pRecord->nTime + 240000)
    {
        pRecord->b35 = true;
        pRecord->nTime = pUpdate->nNow;
    }
}
