struct D2GameStrc;

struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
};

// Where an item is to be put: 1 a body slot, 4 the ground.
struct ItemPlace_140311900
{
    int nKind;                              // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C
};

void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
int sub_000000014031CF90(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nSocketedId, int nItemId, int nMode);   // 0x000000014031CF90
bool sub_000000014031A990(D2UnitStrc* pPlayer, ItemPlace_140311900* pPlace, const int* pItemId, int nCount, bool bFlag);   // 0x000000014031A990
// iblis: differs the second argument is the place and the third points at the item id here

inline int ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0;
}

// PLRSAVE_PlaceCorpseItem (Iblis-Codex): puts an item read from a save into its socket, body slot or on the ground.
// 0x0000000140311900
int sub_0000000140311900(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem, D2UnitStrc* pParent, unsigned int nVersion)
{
    switch (!pItem ? 0 : pItem->dwAnimMode)
    {
    case 6:
        if (pParent)
        {
            UNITS_ChangeAnimMode(pItem, 4);
            if (sub_000000014031CF90(pGame, pPlayer, pItem->dwUnitId, pParent->dwUnitId, 0))
                break;
        }
    default:
        return 13;
    case 1:
        {
            ItemPlace_140311900 tPlace;
            tPlace.nKind = 1;
            tPlace.nPage = 0xFF;
            const int nBodyLoc = ITEMS_GetBodyLocation(pItem);
            tPlace.nX = (unsigned short)nBodyLoc;
            tPlace.nY = 0;
            tPlace.nBodyLoc = nBodyLoc;
            const int nItemId = pItem->dwUnitId;
            if (sub_000000014031A990(pPlayer, &tPlace, &nItemId, 1, false))
                break;
            return 13;
        }
    case 0:
        if (nVersion > 96)
            return 13;
    case 4:
        {
            if (nVersion <= 96 && pItem && pItem->dwAnimMode)
                return 13;
            ItemPlace_140311900 tPlace;
            tPlace.nKind = 4;
            tPlace.nPage = 0xFF;
            tPlace.nX = 0;
            tPlace.nY = 0;
            tPlace.nBodyLoc = 0;
            const int nItemId = !pItem ? -1 : pItem->dwUnitId;
            if (sub_000000014031A990(pPlayer, &tPlace, &nItemId, 1, false))
                break;
            return 13;
        }
    }
    return 0;
}
