struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x24];
    D2SeedStrc tSeed;                       // 0x28
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct GridInfo;
struct Info;
struct BodyLocChance_1D298D8
{
    int nBodyLoc;                           // 0x00
    int nChance;                            // 0x04
};
extern GridInfo g_GridInfo;   // 0x00000001418A6950
extern BodyLocChance_1D298D8 g_0000000141C3A6B8[7];   // 0x0000000141C3A6B8

void* PLAYER_GetWeaponForSkill(void* pUnit);   // 0x000000014023B720
// iblis: differs the same record under this unit's own type name
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nIndex, const Info* pInfo);   // 0x000000014023E110
int ITEMSIsA(void* pItem, int nType);   // 0x000000014022CD00
// iblis: differs the same record under this unit's own type name
void ITEMS_UpdateDurability(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001402E4550

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nNew = pSeed->nLowSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nNew >> 32);
    pSeed->nLowSeed = (unsigned int)nNew;
    return (unsigned int)nNew;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, const int& nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    if (pInventory->signature != 0x1020304)
        return nullptr;
    if (nBodyLoc < 0 || nBodyLoc >= 13)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[nBodyLoc];
}

// Wears down the attacker's weapon and one piece of the defender's armor, picked by chance among the seven places.
// 0x000000014034FA40
void sub_000000014034FA40(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (pAttacker && pAttacker->dwUnitType == 0)
    {
        D2UnitStrc* pWeapon = (D2UnitStrc*)PLAYER_GetWeaponForSkill(pAttacker);
        if (pWeapon)
            ITEMS_UpdateDurability(pGame, pAttacker, pWeapon);
    }

    if (!pDefender || pDefender->dwUnitType != 0)
        return;
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pDefender);
    if (!pInventory)
        return;

    D2UnitStrc* apItems[7] = {};
    int nTotal = 0;
    for (int i = 0; i < 7; ++i)
    {
        D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, g_0000000141C3A6B8[i].nBodyLoc);
        if (pItem && ITEMSIsA(pItem, 50))
        {
            apItems[i] = pItem;
            nTotal += g_0000000141C3A6B8[i].nChance;
        }
    }

    if (nTotal > 0)
    {
        int nIndex = SEED_RollLimitedRandomNumber(&pDefender->tSeed, 7);
        int nRoll = SEED_RollLimitedRandomNumber(&pDefender->tSeed, nTotal);
        do
        {
            D2UnitStrc* pItem = apItems[nIndex];
            if (pItem)
            {
                if (nRoll < g_0000000141C3A6B8[nIndex].nChance)
                {
                    ITEMS_UpdateDurability(pGame, pDefender, pItem);
                    break;
                }
                nRoll -= g_0000000141C3A6B8[nIndex].nChance;
            }
            nIndex = (nIndex + 1) % 7;
        } while (nRoll >= 0);
    }
}
