// Iblis-Codex PLRSAVE2_WriteIronGolemSection (1.14d 0x00569A00, Source/D2Game/PLAYER/PlrSave2.cpp), made x64.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2PetNodeStrc
{
    char unk00[0x4];
    unsigned int nUnitId;                   // 0x04
};
struct D2PetListStrc
{
    D2PetNodeStrc* pFirst;                  // 0x00
    char unk08[0x18];
};
struct D2PlayerPetStrc
{
    D2PetListStrc* pPetLists;               // 0x00
};
struct D2PlayerDataStrc
{
    char unk00[0x98];
    D2PlayerPetStrc* pPlayerPets;           // 0x98
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk10[0x28];
    int nSkillLevel;                        // 0x38
    char unk3C[0x8];
    int nOwnerGUID;                         // 0x44
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char unk0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk18[0xE8];
    D2SkillListStrc* pSkills;               // 0x100
    char unk108[0x20];
    unsigned int dwFlagEx;                  // 0x128
    char unk12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char _unk0x107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DataTablesStrc
{
    char unk00[0x1300];
    int nPetTypeTxtRecordCount;             // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct BitWriter_14032E870
{
    void* pData;                            // 0x00
    long long nBitCount;                    // 0x08
    long long nBytePos;                     // 0x10
    long long nBitPos;                      // 0x18
    int nError;                             // 0x20
};
extern void* g_0000000141731C28[];   // 0x0000000141731C28
struct Callback_1403A2090
{
    void** pVtbl;
    void* pTarget;
};

// iblis: differs the callback here is the two-pointer object the caller builds
int sub_000000014027C790(D2UnitStrc* pItem, BitWriter_14032E870* pWriter, int nA, int nB, int nC, Callback_1403A2090* pCallback);   // 0x000000014027C790
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0

// Its verified body: the link knew it leaves r8 alone.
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

// SUnit.cpp, inlined by LTCG
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnitList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppUnitList)
        return nullptr;
    for (D2UnitStrc* pUnit = ppUnitList[0]; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    return nullptr;
}

// Units.cpp, inlined by LTCG
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

// PlayerPets.cpp, inlined by LTCG
inline D2UnitStrc* PLAYERPETS_GetFirstPetByType(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData)
        return nullptr;
    D2_ASSERT(pGame->nItemsTxtVersion >= 1 && pGame->nItemsTxtVersion <= 3);
    if (nPetType >= g_aDataTables[pGame->nItemsTxtVersion].pDataTables->nPetTypeTxtRecordCount)
        return nullptr;
    D2PlayerPetStrc* pPlayerPets = pPlayerData->pPlayerPets;
    if (!pPlayerPets)
        return nullptr;
    D2PetListStrc* pPetList = &pPlayerPets->pPetLists[nPetType];
    if (!pPetList || !pPetList->pFirst)
        return nullptr;
    return SUNIT_GetServerUnit(pGame, 1, pPetList->pFirst->nUnitId);
}

// Skills.cpp, inlined by LTCG
inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromUnitAndId(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pResult = nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId != nSkillId)
            continue;
        if (!pResult)
            pResult = pSkill;
        else if (pSkill->nOwnerGUID == -1)
            pResult = pSkill;
        else if (pResult->nOwnerGUID != -1 && pSkill->nSkillLevel > pResult->nSkillLevel)
            pResult = pSkill;
    }
    return pResult;
}

// Inventory.cpp, inlined by LTCG
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}

inline unsigned long long GetBytesUsed(const BitWriter_14032E870* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return nBytes;
}

// SaveItems, inlined by LTCG
inline int D2GAME_SAVE_SerializeItem(D2UnitStrc* pItem, unsigned char* pData, int nSize)
{
    Callback_1403A2090 tCallback = { g_0000000141731C28, nullptr };
    if (pItem->dwFlagEx & 0x8000)
        return 0;
    BitWriter_14032E870 tWriter;
    tWriter.pData = pData;
    tWriter.nBitCount = (long long)nSize * 8;
    tWriter.nBytePos = 0;
    tWriter.nBitPos = 0;
    tWriter.nError = 0;
    sub_000000014027C790(pItem, &tWriter, 1, 1, 0, &tCallback);
    D2_ASSERT(!tWriter.nError);
    const int nBytes = (int)GetBytesUsed(&tWriter);
    D2_ASSERT(nBytes);
    return nBytes;
}

// 0x00000001403A2090
int PLRSAVE2_WriteIronGolemSection(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char** ppSection, const unsigned char* pEnd)
{
    unsigned char* pData = *ppSection;
    if (pGame->nItemsTxtVersion == 1)
        return 0;

    *(unsigned short*)pData = 0x666B;
    unsigned char* pFlag = pData + 2;

    D2UnitStrc* pIronGolem = PLAYERPETS_GetFirstPetByType(pGame, pPlayer, 3);
    D2UnitStrc* pGolemItem;
    if (pIronGolem && pIronGolem->dwClassId == 0x123 && SKILLS_GetHighestLevelSkillFromUnitAndId(pPlayer, 90)
        && (pGolemItem = INVENTORY_GetFirstItem(static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pIronGolem)))) != nullptr
        && pGolemItem->dwUnitType == 4)
    {
        *pFlag = 1;
        pData += 3;
        const int nLength = D2GAME_SAVE_SerializeItem(pGolemItem, pData, (int)(pEnd - pData));
        if (nLength <= 0)
            *pFlag = 0;
        pData += nLength;
    }
    else
    {
        *pFlag = 0;
        pData += 3;
    }

    *ppSection = pData;
    return 0;
}
