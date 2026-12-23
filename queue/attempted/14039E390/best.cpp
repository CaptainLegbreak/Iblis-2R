// MONSTERAI_AssignHireling: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterAI.cpp), with the pet lookup,
// the 0x9B packet and the owner data of the verified 0x1403C0920 and 0x1403B4DD0.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nDifficulty;              // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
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
struct Target_14035EB80
{
    int nId;
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
template<class T>
inline void D2GAME_SendPacket(Target_14035EB80* pTarget, const T& tPacket)
{
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

#pragma pack(push, 1)
struct D2GSPacketSrv9B
{
    unsigned char nHeader;                  // 0x00
    unsigned short nName;                   // 0x01
    int nCost;                              // 0x03
};
#pragma pack(pop)

struct D2PetNodeStrc
{
    char unk0x00[0x4];
    int nPetId;                             // 0x04
};
struct Record_140362190
{
    D2PetNodeStrc* pFirstPet;               // 0x00
    char unk0x08[0x18];
};
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    Record_140362190** pPetList;            // 0x98
    char unk0xA0[0x50];
    Target_14035EB80* pClient;              // 0xF0
};
struct D2GameStrc;
struct AiControl_14039E390
{
    char unk0x00[0x38];
    unsigned short nFlags;                  // 0x38
    char unk0x3A[0x60 - 0x3A];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x8];
    unsigned char nComponent[16];           // 0x08
    char unk0x18[0x20 - 0x18];
    unsigned char nMonUmod[10];             // 0x20
    char unk0x2A[0x38 - 0x2A];
    AiControl_14039E390* pAiControl;        // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2MonsterDataStrc* pMonsterData;    // 0x010
    };
    char unk0x18[0x124 - 0x18];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x130 - 0x128];
    int dwNodeIndex;                        // 0x130
    char unk0x134[0x158 - 0x134];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2DataTablesStrc
{
    char unk0x00[0x1300];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct D2MercDataStrc
{
    unsigned short nMercName;               // 0x00
    char unk0x02[0x2];
    int dwSeed;                             // 0x04
};
struct D2PetInfoStrc
{
    int nSeed;                              // 0x00
    int nName;                              // 0x04
    int nHirelingId;                        // 0x08
    D2PetInfoStrc() {}
};
struct D2HirelingInitStrc
{
    int nId;                                // 0x00
    int nLevel;                             // 0x04
    int nHitpoints;                         // 0x08
    int nStrength;                          // 0x0C
    int nDexterity;                         // 0x10
    int nGold;                              // 0x14
    int nExperience;                        // 0x18
    int nDefense;                           // 0x1C
    int nMinDamage;                         // 0x20
    int nMaxDamage;                         // 0x24
    int field_34;                           // 0x28
    unsigned short nFlags;                  // 0x2C
    D2HirelingInitStrc() {}
};
struct D2HirelingTxt
{
    char unk0x00[0xC];
    int nAct;                               // 0x0C
};

typedef void (*UModFn)(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);
extern UModFn g_00000001419F2A50[];   // 0x00000001419F2A50

void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int nArg3);   // 0x0000000140379F40
// iblis: differs the same objects, seen through the types this unit names
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nNodeIndex);   // 0x00000001404367B0
// iblis: differs the same objects, seen through the types this unit names
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nUnitId, int bKill);   // 0x00000001403632B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nA, int nB);   // 0x000000014023CB20
// iblis: differs the same objects, seen through the types this unit names
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
// iblis: differs the same record, seen through the type this unit names
D2HirelingTxt* sub_00000001402B5B70(unsigned char nVersion, int bHigh, unsigned short nLevel);   // 0x00000001402B5B70
// iblis: differs the same record, seen through the type this unit names
D2HirelingTxt* sub_00000001402B5AA0(unsigned char nType, int bAlt, unsigned int nId, int nLevel);   // 0x00000001402B5AA0
// iblis: differs the same objects, seen through the types this unit names
int MONSTERS_HirelingInit(int bExpansion, D2UnitStrc* pMonster, int nLowSeed, int nAct, int nDifficulty, D2HirelingInitStrc* pHirelingInit);   // 0x00000001402D4EF0
void sub_0000000140363A00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nType, int nArg5, D2PetInfoStrc* pPetInfo);   // 0x0000000140363A00
// iblis: differs the same objects, seen through the types this unit names
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
// iblis: differs the same objects, seen through the types this unit names
void sub_000000014039EE50(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nLevel);   // 0x000000014039EE50
void sub_000000014039E800(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014039E800

// The helpers defined inline have no call here: the link inlined them.
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
// Its body in view (non-original): the link knew that it leaves r8 alone.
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
inline D2UnitStrc* PLAYERPETS_GetHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData)
        return nullptr;
    Record_140362190* pRecord = nullptr;
    if (DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount > 7 && pPlayerData->pPetList)
        pRecord = &(*pPlayerData->pPetList)[7];
    if (!pRecord || !pRecord->pFirstPet)
        return nullptr;
    return SUNIT_GetServerUnit(pGame, 1, pRecord->pFirstPet->nPetId);
}
inline Target_14035EB80* SUNIT_GetClient(const D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
inline void D2GAME_PACKETS_SendPacket0x9B(Target_14035EB80* pClient, unsigned short nName, int nCost)
{
    D2GSPacketSrv9B tPacket;
    tPacket.nHeader = 0x9B;
    tPacket.nName = nName;
    tPacket.nCost = nCost;
    D2GAME_SendPacket(pClient, tPacket);
}
inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType)
{
    if (pUnit->dwUnitType != 1)
        return;
    AiControl_14039E390* pAiControl;
    if (!pUnit->pMonsterData)
        pAiControl = nullptr;
    else
        pAiControl = pUnit->pMonsterData->pAiControl;
    pAiControl->nFlags &= 0xFFFC;
    pAiControl->nOwnerId = nOwnerId;
    pAiControl->nOwnerType = nOwnerType;
    pAiControl->pGame = pGame;
}
inline int MONSTERS_GetActFromHirelingTxt(unsigned char nVersion, int bExpansion, unsigned short nName)
{
    D2HirelingTxt* pRecord = sub_00000001402B5B70(nVersion, bExpansion, nName);
    if (pRecord)
        return pRecord->nAct - 1;
    return 0;
}
inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
    {
        return nullptr;
    }
    return pMonsterData->nMonUmod;
}
inline void D2GAME_BOSSES_AssignUMod(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique)
{
    if (pUnit->dwUnitType != 1)
    {
        return;
    }

    unsigned char* pUMods = MONSTERUNIQUE_GetUMods(pUnit);
    if (!pUMods)
    {
        return;
    }

    unsigned char* pUMod = pUMods;
    for (int i = 0; i < 9; ++pUMod, ++i)
    {
        if (!*pUMod)
        {
            pUMods[i] = nUMod;
            if (g_00000001419F2A50[nUMod])
            {
                g_00000001419F2A50[nUMod](pUnit, nUMod, bUnique);
            }
            return;
        }
    }
}
inline void MONSTER_SetComponent(D2UnitStrc* pUnit, int nComponent, int nValue)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nComponent[nComponent] = nValue;

}

// 0x000000014039E390
void MONSTERAI_AssignHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pUnit, unsigned short nSaveVersion, D2MercDataStrc* pMercData, int bDead)
{
    if (!pPlayer || !pUnit || !pMercData || pPlayer->dwUnitType != 0)
    {
        return;
    }

    pUnit->dwFlags |= 0x4020200;

    sub_0000000140379F40(pUnit, 2, 0);

    if (!bDead)
    {
        sub_00000001404367B0(pGame, pUnit, nullptr, pPlayer->dwNodeIndex);
    }

    D2UnitStrc* pPet = PLAYERPETS_GetHireling(pGame, pPlayer);
    if (pPet)
    {
        D2GAME_PACKETS_SendPacket0x9B(SUNIT_GetClient(pPlayer), 0xFFFF, 0);

        AIGENERAL_SetOwnerData(pGame, pPet, -1, 1);
        sub_00000001403632B0(pGame, pPlayer, pPet->id, 0);
        const int nPetId = pPet->id;
        sub_000000014023CB20(UNITS_GetRoom(pPet), 1, nPetId);
        Remove(pGame, pPet);
    }

    D2HirelingInitStrc hirelingInit;
    unsigned int nHirelingId;
    {
        D2PetInfoStrc petInfo;
        petInfo.nSeed = pMercData->dwSeed;
        petInfo.nName = pMercData->nMercName;
        const int nAct = MONSTERS_GetActFromHirelingTxt(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, pMercData->nMercName);
        const int nDifficulty = pGame->nDifficulty;
        if (!MONSTERS_HirelingInit(pGame->nItemsTxtVersion != 1, pPlayer, pMercData->dwSeed, nAct, nDifficulty, &hirelingInit))
        {
            return;
        }

        nHirelingId = hirelingInit.nId;
        petInfo.nHirelingId = nHirelingId;
        sub_0000000140363A00(pGame, pPlayer, pUnit, 7, 1, &petInfo);
    }

    pUnit->dwFlags |= 0x80000000;
    AIGENERAL_SetOwnerData(pGame, pUnit, pPlayer->id, pPlayer->dwUnitType);

    if (nSaveVersion == 0xFFFF)
    {
        if (!sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, (unsigned short)nHirelingId, hirelingInit.nLevel))
        {
            return;
        }
        const int nLevel = hirelingInit.nLevel;

        STATLIST_SetUnitStat(pUnit, 13, hirelingInit.nExperience, 0);
        sub_000000014039EE50(pGame, pPlayer, pUnit, nLevel);
        sub_000000014039E800(pGame, pPlayer);
    }

    D2GAME_BOSSES_AssignUMod(pUnit, 0x13, 0);

    MONSTER_SetComponent(pUnit, 0, 0);
    MONSTER_SetComponent(pUnit, 5, 0);
    MONSTER_SetComponent(pUnit, 6, 0);
    MONSTER_SetComponent(pUnit, 7, 0);
    MONSTER_SetComponent(pUnit, 1, 0);
}
