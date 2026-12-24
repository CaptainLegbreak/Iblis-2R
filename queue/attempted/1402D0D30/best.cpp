
struct Unit;
struct Inventory
{
    int sub_0000000140240590(struct Unit* pItem, int* pSlot, int nArg);   // 0x0000000140240590
    int sub_000000014023F460(struct Unit* pItem, int nPage, int* pX, int* pY, bool bArg);   // 0x000000014023F460
};
struct Unit_140236970;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

int sub_0000000140235DC0(Unit* pPlayer, Unit* pItem, int* pBodyLoc);   // 0x0000000140235DC0
int sub_0000000140228CE0(Unit* item);   // 0x0000000140228CE0
int sub_0000000140228E10(Inventory* inventory, Unit* item);   // 0x0000000140228E10
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0

// Where an item sits: 1 = body location, 2 = belt slot, 0 = inventory cell (x, y).
struct ItemPlace_1402D0D30
{
    int nLocation;                          // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C
};

struct OptionalItemPlace_1402D0D30
{
    ItemPlace_1402D0D30 tValue;             // 0x00
    bool bHasValue;                         // 0x10

    OptionalItemPlace_1402D0D30()
    {
        bHasValue = false;
    }
    explicit OptionalItemPlace_1402D0D30(int nBodyLoc)
    {
        bHasValue = true;
        tValue.nLocation = 1;
        tValue.nPage = 0xFF;
        tValue.nX = (unsigned short)nBodyLoc;
        tValue.nY = 0;
        tValue.nBodyLoc = nBodyLoc;
    }
    OptionalItemPlace_1402D0D30(const ItemPlace_1402D0D30& tPlace)
    {
        bHasValue = true;
        tValue = tPlace;
    }
};

inline Inventory* GetInventory_1402D0D30(Unit* pUnit)
{
    return static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit)));
}

// Finds where the item is on the player: a body location, a belt slot, or a free inventory cell.
// 0x00000001402D0D30
OptionalItemPlace_1402D0D30 sub_00000001402D0D30(D2GameStrc* pGame, Unit* pPlayer, Unit* pItem)
{
    int nValue;
    if (sub_0000000140235DC0(pPlayer, pItem, &nValue))
        return OptionalItemPlace_1402D0D30(nValue);

    if (sub_0000000140228CE0(pItem) && sub_0000000140228E10(GetInventory_1402D0D30(pPlayer), pItem)
        && GetInventory_1402D0D30(pPlayer)->sub_0000000140240590(pItem, &nValue, 0))
        return ItemPlace_1402D0D30{ 2, 0xFF, (unsigned short)nValue, 0, 0 };

    int nPage = sub_00000001402385C0(reinterpret_cast<D2UnitStrc*>(pPlayer), 0, pGame->nItemsTxtVersion != 1);
    int nY;
    if (GetInventory_1402D0D30(pPlayer)->sub_000000014023F460(pItem, nPage, &nValue, &nY, false))
        return ItemPlace_1402D0D30{ 0, 0, (unsigned short)nValue, (unsigned short)nY, 0 };
    return OptionalItemPlace_1402D0D30();
}
