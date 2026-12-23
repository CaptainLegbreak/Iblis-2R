#include "D2Assert.h"

struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
};

struct D2UnitStrc;

struct D2InventoryGridStrc
{
    char _unk0x00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};

struct D2InventoryGridInfoStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x28 - 0x08];
    D2SeedStrc pSeed;                       // 0x28
};

struct Record_14006CAE0
{
    char _unk0x00[0x5E];
    short nMonEquipRow;                     // 0x5E
};

struct D2MonEquipTxt
{
    short nMonster;                         // 0x00
    short nLevel;                           // 0x02
    unsigned char nOnInit;                  // 0x04
    char _unk0x05[0x08 - 0x05];
    int aItemCodes[3];                      // 0x08
    char aBodyLocs[3];                      // 0x14
    char aQualities[3];                     // 0x17
    char _unk0x1A[0x1C - 0x1A];
};

struct D2DataTablesStrc
{
    char _unk0x00[0x12C8];
    D2MonEquipTxt* pMonEquipTxt;            // 0x12C8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

struct D2MonsterEquipmentStrc
{
    int nItemCode;                          // 0x00
    char nBodyLoc;                          // 0x04
    char bOwnerItem;                        // 0x05
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
// iblis: differs the same object, seen through the types this unit names
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2InventoryGridStrc* sub_0000000140285100(D2InventoryStrc* pInventory, unsigned long long nIndex, const D2InventoryGridInfoStrc* pInfo);   // 0x0000000140285100
// iblis: differs the same object, seen through the types this unit names
int sub_000000014026E470(D2UnitStrc* pUnit);   // 0x000000014026E470
void sub_00000001403AB600(D2GameStrc* pGame, D2UnitStrc* pMonster, D2MonsterEquipmentStrc* pItemCode, int nItemLevel, int nQuality);   // 0x00000001403AB600

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2MonEquipTxt* SKILLITEM_GetMonEquipTxtRecord(unsigned char nDataSet, int nMonsterId)
{
    Record_14006CAE0* pMonStatsTxt = sub_000000014006CAE0(nDataSet, nMonsterId);
    if (!pMonStatsTxt)
    {
        return nullptr;
    }
    const short nRow = pMonStatsTxt->nMonEquipRow;
    if (nRow < 0)
    {
        return nullptr;
    }
    return &DATATBLS_GetDataTables(nDataSet)->pMonEquipTxt[nRow];
}

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc)
{
    if (pInventory->dwSignature != 0x1020304)
    {
        return nullptr;
    }
    if (static_cast<unsigned int>(nBodyLoc) > 12)
    {
        return nullptr;
    }
    D2InventoryGridStrc* pGrid = sub_0000000140285100(pInventory, 0, (D2InventoryGridInfoStrc*)&g_GridInfo);
    if (!pGrid)
    {
        return nullptr;
    }
    return pGrid->ppItems[nBodyLoc];
}

// Gives a summoned monster the items its row of the equipment table lists for its level.
// After Iblis-Codex's SKILLS_EquipMonsterFromTable.
// 0x000000014044E510
void SKILLS_EquipMonsterFromTable(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nItemLevel, int bCheckOnInit)
{
    if (!pPet || pPet->dwUnitType != 1)
    {
        return;
    }

    const int nClassId = pPet->dwClassId;
    D2MonEquipTxt* pRecord = SKILLITEM_GetMonEquipTxtRecord(pGame->nDataSet, nClassId);
    if (!pRecord)
    {
        return;
    }

    if (bCheckOnInit && !pRecord->nOnInit)
    {
        return;
    }

    D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pPet));
    if (!pInventory)
    {
        return;
    }

    while (pRecord->nMonster == nClassId && pRecord->nLevel > nSkillLevel)
    {
        ++pRecord;
    }

    for (; pRecord->nMonster == nClassId; ++pRecord)
    {
        int nMax = 0;
        while (nMax < 3 && pRecord->aBodyLocs[nMax] > 0 && pRecord->aBodyLocs[nMax] < 11)
        {
            ++nMax;
        }

        if (nMax <= 0)
        {
            continue;
        }

        const int nIndex = SEED_RollLimitedRandomNumber(&pPet->pSeed, nMax);
        const int nBodyLoc = pRecord->aBodyLocs[nIndex];
        if (INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc))
        {
            continue;
        }

        int nQuality = pRecord->aQualities[nIndex];
        if (nQuality < 0 || nQuality >= 8)
        {
            nQuality = 0;
        }

        int nItemCode = pRecord->aItemCodes[nIndex];
        if (nItemCode == 0x20202020 && pUnit)
        {
            D2InventoryStrc* pOwnerInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pUnit));
            if (!pOwnerInventory)
            {
                continue;
            }

            D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pOwnerInventory, nBodyLoc);
            if (!pItem)
            {
                continue;
            }

            nItemCode = sub_000000014026E470(pItem);
        }

        D2MonsterEquipmentStrc tItemCode;
        tItemCode.nItemCode = nItemCode;
        tItemCode.nBodyLoc = static_cast<char>(nBodyLoc);
        tItemCode.bOwnerItem = 1;
        sub_00000001403AB600(pGame, pPet, &tItemCode, nItemLevel, nQuality);
    }
}
