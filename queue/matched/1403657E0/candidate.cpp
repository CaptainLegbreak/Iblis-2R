#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct PetNode_1403657E0
{
    unsigned int dwFlags;                   // 0x00
    int nPetId;                             // 0x04
    int nSeed;                              // 0x08
    int nName;                              // 0x0C
    int nStats;                             // 0x10
    PetNode_1403657E0* pNext;               // 0x18
};

struct PetSlot_1403657E0
{
    PetNode_1403657E0* pFirst;              // 0x00
    char unk0x08[0x18];
};

struct PetList_1403657E0
{
    PetSlot_1403657E0* pSlots;              // 0x00
};

struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    PetList_1403657E0* pPetList;              // 0x98
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0xD8 - 0x018];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0x0E0[0x124 - 0x0E0];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x158 - 0x128];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    uint8_t nVersion;                       // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1300];
    int nPetTypes;                          // 0x1300
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Target_14035EB80
{
    int nId;                                // 0x000
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
void sub_000000014035C980(Target_14035EB80* target, int, int mode, int field8, int field4, unsigned short field2, int fieldC, int field10, int field14);   // 0x000000014035C980
// iblis: differs the callers fill the whole register for the mode, so it was an int at the call, and has the last value in edx
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0

// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown type.
// (Verified on its own; repeated here because the original keeps its registers across the call.)
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

__forceinline int GetClassId(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}

#pragma pack(push, 1)
struct PetPacket_1403657E0
{
    uint16_t nHeader;                       // 0x00
    uint8_t nPetType;                       // 0x02
    uint16_t nClassId;                      // 0x03
    int nOwnerId;                           // 0x05
    int nPetId;                             // 0x09

    __forceinline void SetHeader(int n) { nHeader = static_cast<uint16_t>(n); }
};
#pragma pack(pop)

inline void Send(Target_14035EB80* pTarget, const void* pData, const void* pEnd)
{
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = {static_cast<const char*>(pData), static_cast<const char*>(pEnd)};
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

inline void SendPet(Target_14035EB80* pTarget, uint8_t nPetType, int nClassId, int nOwnerId, int nPetId)
{
    PetPacket_1403657E0 tPacket;
    tPacket.nClassId = nClassId;
    // non-original: the header as two bytes, which the compiler joins too late to keep it in a register
    reinterpret_cast<uint8_t*>(&tPacket)[0] = 0x7A;
    reinterpret_cast<uint8_t*>(&tPacket)[1] = 0x01;
    tPacket.nPetType = nPetType;
    tPacket.nPetId = nPetId;
    tPacket.nOwnerId = nOwnerId;
    if (pTarget)
        Send(pTarget, &tPacket, &tPacket + 1);
}

__forceinline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

__forceinline D2DataTablesStrc* GetTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Tells a client about every living pet of a player; the mercenary (type 7) goes out with its name and seed.
// 0x00000001403657E0
void sub_00000001403657E0(Target_14035EB80* pClient, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    const int nOwnerId = pPlayer->dwUnitId;
    D2PlayerDataStrc* pData = pPlayer->pPlayerData;
    D2GameStrc* pGame = pPlayer->pUnkD8;
    const bool bValid = pData != nullptr && pGame != nullptr;
    if (!bValid)
        return;
    PetList_1403657E0* pPets = pData->pPetList;
    if (!pPets)
        return;
    const uint8_t nVersion = pPlayer->nVersion;
    for (int i = 0; i < GetTables(nVersion)->nPetTypes; ++i)
    {
        PetSlot_1403657E0* pSlot = &pPets->pSlots[i];
        if (!pSlot)
            continue;
        for (PetNode_1403657E0* p = pSlot->pFirst; p; p = p->pNext)
        {
            if (p->dwFlags & 1)
                continue;
            D2UnitStrc* pPet = FindUnit(pGame, 1, p->nPetId);
            if (!pPet)
                continue;
            switch (i)
            {
            case 7:
            {
                const int nSeed = p->nSeed;
                const int nClassId = GetClassId(pPet);
                const int nName = p->nName;
                const int nStats = p->nStats;
                sub_000000014035C980(pClient, nStats, 7, p->nPetId, nOwnerId, nClassId, nStats, nSeed, nName);
                sub_00000001402AA2B0(pPet);
                pPet->dwFlags |= 1;
                break;
            }
            default:
                SendPet(pClient, i, GetClassId(pPet), nOwnerId, p->nPetId);
                break;
            }
        }
    }
}
