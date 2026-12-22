
struct Unit;
struct Inventory
{
    int sub_0000000140287520(struct Unit* pItem, int* pSlot, int nArg);   // 0x0000000140287520
    int sub_0000000140286420(struct Unit* pItem, int nPage, int* pX, int* pY, bool bArg);   // 0x0000000140286420
};
struct Unit_14027D6D0;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

int sub_000000014027CB60(Unit* pPlayer, Unit* pItem, int* pBodyLoc);   // 0x000000014027CB60
int sub_000000014026FAC0(Unit* item);   // 0x000000014026FAC0
int sub_000000014026FBE0(Inventory* inventory, Unit* item);   // 0x000000014026FBE0
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560

// Where an item sits: 1 = body location, 2 = belt slot, 0 = inventory cell (x, y).
struct ItemPlace_14031A300
{
    int nLocation;                          // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C
};

struct OptionalItemPlace_14031A300
{
    ItemPlace_14031A300 tValue;             // 0x00
    bool bHasValue;                         // 0x10

    OptionalItemPlace_14031A300()
    {
        bHasValue = false;
    }
    explicit OptionalItemPlace_14031A300(int nBodyLoc)
    {
        bHasValue = true;
        tValue.nLocation = 1;
        tValue.nPage = 0xFF;
        tValue.nX = (unsigned short)nBodyLoc;
        tValue.nY = 0;
        tValue.nBodyLoc = nBodyLoc;
    }
    OptionalItemPlace_14031A300(const ItemPlace_14031A300& tPlace)
    {
        bHasValue = true;
        tValue = tPlace;
    }
};

inline Inventory* GetInventory_14031A300(Unit* pUnit)
{
    return static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)));
}

// Finds where the item is on the player: a body location, a belt slot, or a free inventory cell.
// 0x000000014031A300
OptionalItemPlace_14031A300 sub_000000014031A300(D2GameStrc* pGame, Unit* pPlayer, Unit* pItem)
{
    int nValue;
    if (sub_000000014027CB60(pPlayer, pItem, &nValue))
        return OptionalItemPlace_14031A300(nValue);

    if (sub_000000014026FAC0(pItem) && sub_000000014026FBE0(GetInventory_14031A300(pPlayer), pItem)
        && GetInventory_14031A300(pPlayer)->sub_0000000140287520(pItem, &nValue, 0))
        return ItemPlace_14031A300{ 2, 0xFF, (unsigned short)nValue, 0, 0 };

    int nPage = sub_000000014027F560(reinterpret_cast<D2UnitStrc*>(pPlayer), 0, pGame->nItemsTxtVersion != 1);
    int nY;
    if (GetInventory_14031A300(pPlayer)->sub_0000000140286420(pItem, nPage, &nValue, &nY, false))
        return ItemPlace_14031A300{ 0, 0, (unsigned short)nValue, (unsigned short)nY, 0 };
    return OptionalItemPlace_14031A300();
}
