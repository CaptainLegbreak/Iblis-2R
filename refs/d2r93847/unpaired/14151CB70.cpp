// 0x000000014151CB70  bc\sort.h
// D2R-only (loot filter sorting): bc::sort's median of three: returns the middle one of three entries by the
// checked comparison (0x14151BEA0), each comparison taking its own copy of the predicate.

struct D2LootFilterEntryStrc;

struct D2LootFilterLessContext
{
    void* pReserved;                                   // +0x00
    void* pContext;                                    // +0x08
};

struct D2LootFilterLessStrc
{
    bool (*pfnLess)(void* pContext, const D2LootFilterEntryStrc* pLeft, const D2LootFilterEntryStrc* pRight);   // +0x00
    D2LootFilterLessContext tContext;                  // +0x08

    D2LootFilterLessStrc(const D2LootFilterLessStrc& tOther) : pfnLess(tOther.pfnLess), tContext(tOther.tContext) {}
};

bool sub_000000014151BEA0(D2LootFilterLessStrc* pLess, const D2LootFilterEntryStrc* pLeft, const D2LootFilterEntryStrc* pRight);   // 0x000000014151BEA0

inline bool LOOTFILTER_Less(D2LootFilterLessStrc tLess, const D2LootFilterEntryStrc* pLeft, const D2LootFilterEntryStrc* pRight)
{
    return sub_000000014151BEA0(&tLess, pLeft, pRight);
}

// 0x000000014151CB70
const D2LootFilterEntryStrc* sub_000000014151CB70(const D2LootFilterEntryStrc* pA, const D2LootFilterEntryStrc* pB, const D2LootFilterEntryStrc* pC, D2LootFilterLessStrc tLess)
{
    if (LOOTFILTER_Less(tLess, pA, pB))
    {
        if (LOOTFILTER_Less(tLess, pB, pC))
        {
            return pB;
        }

        if (LOOTFILTER_Less(tLess, pA, pC))
        {
            return pC;
        }

        return pA;
    }

    if (LOOTFILTER_Less(tLess, pA, pC))
    {
        return pA;
    }

    if (LOOTFILTER_Less(tLess, pB, pC))
    {
        return pC;
    }

    return pB;
}
