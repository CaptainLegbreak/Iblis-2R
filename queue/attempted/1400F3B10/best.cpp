struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DD1710;   // 0x0000000141DD1710
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470

struct MonsterData_1400F3B10
{
    char unk0x00[0x08];
    unsigned char anComponents[16];         // 0x08
};

struct ItemData_1400F3B10
{
    char unk0x00[0x18];
    unsigned int dwFlags;                   // 0x18
};

struct Unit
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    union
    {
        MonsterData_1400F3B10* pMonsterData;   // 0x10
        ItemData_1400F3B10* pItemData;      // 0x10
    };
    char unk0x18[0xD0];
    int nOwnerType;                         // 0xE8
    int nOwnerId;                           // 0xEC
    char unk0xF0[0x38];
    unsigned int dwFlags;                   // 0x128
    char unk0x12C[0x91];
    unsigned char nDataSet;                 // 0x1BD
};

struct MonsterStats
{
    char unk0x00[0x04];
    unsigned char anFlags[4];               // 0x04
};

struct Composit_1400F3B10
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
    unsigned char n04;                      // 0x04
    unsigned char n05;                      // 0x05
};

int sub_0000000140255BE0(Unit* pUnit, int nState);   // 0x0000000140255BE0
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
int sub_00000001400F37E0(Unit* pUnit, unsigned char nComponent);   // 0x00000001400F37E0
Unit* INVENTORY_GetCompositItem(void* pInventory, unsigned char nComponent);   // 0x000000014023FD90
int sub_0000000140227630(Unit* pItem);   // 0x0000000140227630
void sub_00000001400F3290(Unit* pUnit, void* pInventory, int nType, Composit_1400F3B10* pComposit);   // 0x00000001400F3290
int sub_000000014028F7F0(unsigned char nComponent, Composit_1400F3B10* pComposit);   // 0x000000014028F7F0
extern int g_0000000141DEAAC0[];   // 0x0000000141DEAAC0
MonsterStats* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
int MONSTERS_GetComponentCode(Unit* pUnit, unsigned int nComponent, unsigned int nVariant);   // 0x00000001402965B0

inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    UnitHashTable_140067470* pTable = nUnitType == 3 ? &g_0000000141DD1710 : &g_0000000141DCF310[nUnitType];
    return sub_0000000140067470(pTable, nUnitId & 0x7F, nUnitId, nUnitType);
}

inline Unit* UNITS_GetOwner(Unit* pUnit)
{
    if (!(pUnit->dwFlags & 0x400))
        return nullptr;
    return CLIENT_FindUnit(pUnit->nOwnerId, pUnit->nOwnerType);
}

inline Unit* ENGINE_GetInventoryUnit(Unit* pUnit)
{
    Unit* pUnit2 = pUnit;
    if (pUnit && (pUnit->dwFlags & 8) && sub_0000000140255BE0(pUnit, 38))
    {
        pUnit2 = UNITS_GetOwner(pUnit);
        if (!pUnit2)
            pUnit2 = pUnit;
    }
    return pUnit2;
}

inline void* ENGINE_GetInventory(Unit* pUnit)
{
    return sub_0000000140236970(ENGINE_GetInventoryUnit(pUnit));
}

inline bool COMPOSIT_IsArmor(unsigned char nComponent)
{
    return nComponent == 1 || nComponent == 2 || nComponent == 3 || nComponent == 4 || nComponent == 8 || nComponent == 9;
}

inline bool ITEMS_IsUsable(Unit* pItem)
{
    if (!pItem)
        return false;
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (pItem->pItemData->dwFlags & 0x100)
            return false;
        if (pItem->pItemData->dwFlags & 0x4000)
            return false;
    }
    return true;
}

inline unsigned char MONSTERS_GetComponent(Unit* pUnit, unsigned char nComponent)
{
    if (!pUnit || pUnit->dwUnitType != 1 || nComponent >= 16)
        return 0;
    if (!pUnit->pMonsterData)
        return 0;
    return pUnit->pMonsterData->anComponents[nComponent];
}

inline unsigned char UNITS_GetVersion(const Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

inline int MONSTATS_CheckFlag16(unsigned char nVersion, int nClass)
{
    MonsterStats* pStats = sub_0000000140067150(nVersion, nClass);
    if (!pStats)
        return 0;
    return pStats->anFlags[2] & 1;
}

// The four letters of the picture a unit wears on one component; "lit " when nothing says otherwise.
// 0x00000001400F3B10
int sub_00000001400F3B10(Unit* pUnit, int nType, int nClass, int nMode, unsigned char nComponent)
{
    int nCode = 0x2074696C;
    if (nType == 0)
    {
        void* pInventory = ENGINE_GetInventory(pUnit);
        if (pInventory)
        {
            if (COMPOSIT_IsArmor(nComponent))
            {
                if (nMode != 17 && nMode != 0)
                {
                    Composit_1400F3B10 tComposit;
                    sub_00000001400F3290(pUnit, pInventory, nType, &tComposit);
                    nCode = g_0000000141DEAAC0[sub_000000014028F7F0(nComponent, &tComposit)];
                }
            }
            else
            {
                nCode = sub_00000001400F37E0(pUnit, nComponent);
                if (nCode == 0)
                {
                    Unit* pItem = INVENTORY_GetCompositItem(pInventory, nComponent);
                    if (ITEMS_IsUsable(pItem))
                        nCode = sub_0000000140227630(pItem);
                }
            }
        }
    }
    else if (nType == 1)
    {
        unsigned char nVariant = MONSTERS_GetComponent(pUnit, nComponent);
        bool bHas = true;
        if (nMode == 12 || nMode == 0)
            bHas = MONSTATS_CheckFlag16(UNITS_GetVersion(pUnit), nClass) ? true : false;
        if (bHas)
            nCode = MONSTERS_GetComponentCode(pUnit, nComponent, nVariant);
    }
    if (nCode == 0)
        nCode = 0x2074696C;
    return nCode;
}
