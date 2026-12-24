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
extern GridInfo g_GridInfo;   // 0x0000000141995918
extern BodyLocChance_1D298D8 g_0000000141D298D8[7];   // 0x0000000141D298D8

void* Weapon(void* pUnit);   // 0x00000001402826C0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nIndex, const Info* pInfo);   // 0x0000000140285100
int IsA(void* pItem, int nType);   // 0x0000000140273980
void sub_000000014032D7E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x000000014032D7E0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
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
// 0x000000014039AF60
void sub_000000014039AF60(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (pAttacker && pAttacker->dwUnitType == 0)
    {
        D2UnitStrc* pWeapon = (D2UnitStrc*)Weapon(pAttacker);
        if (pWeapon)
            sub_000000014032D7E0(pGame, pAttacker, pWeapon);
    }

    if (!pDefender || pDefender->dwUnitType != 0)
        return;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pDefender);
    if (!pInventory)
        return;

    D2UnitStrc* apItems[7] = {};
    int nTotal = 0;
    for (int i = 0; i < 7; ++i)
    {
        D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, g_0000000141D298D8[i].nBodyLoc);
        if (pItem && IsA(pItem, 50))
        {
            nTotal += g_0000000141D298D8[i].nChance;
            apItems[i] = pItem;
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
                if (nRoll < g_0000000141D298D8[nIndex].nChance)
                {
                    sub_000000014032D7E0(pGame, pDefender, pItem);
                    break;
                }
                nRoll -= g_0000000141D298D8[nIndex].nChance;
            }
            nIndex = (nIndex + 1) % 7;
        } while (nRoll >= 0);
    }
}
