struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

// From the verified 0x1403AE280 unit (the search callback this function passes).
struct Item_1403AE280
{
    char unk0x00[0x08];
    unsigned int nKey;   // 0x08
};

// Same layout as Search_1403AE280 in the 0x1403AE280 unit; the padding is a plain field so /GS adds no cookie.
struct Search_1403AE2C0
{
    Item_1403AE280* pBest;      // 0x00
    unsigned int nBestKey;      // 0x08
    unsigned int nPad0C;        // 0x0C
    Item_1403AE280* pFallback;  // 0x10
    unsigned int nFallbackKey;  // 0x18
    unsigned int nFloor;        // 0x1C
    unsigned int nSeen;         // 0x20
};

struct Context_1403AE280;
int sub_00000001403AE280(Context_1403AE280* pContext, Item_1403AE280* pItem);   // 0x00000001403AE280

// The area to search: a room and two extents.
struct Area_1403AE2C0
{
    D2ActiveRoomStrc* pRoom;    // 0x00
    int nX;                     // 0x08
    int nY;                     // 0x0C
    Area_1403AE2C0(D2ActiveRoomStrc* pRoomIn, int nXIn, int nYIn) : pRoom(pRoomIn), nX(nXIn), nY(nYIn) {}
};

typedef int (*SearchFn_1403AE2C0)(Context_1403AE280* pContext, Item_1403AE280* pItem);
struct Owner_1403AE2C0;
void sub_00000001403ACFE0(Owner_1403AE2C0* pOwner, D2UnitStrc* pUnit, Area_1403AE2C0 tArea, int nRange, int nFlags,
                          SearchFn_1403AE2C0 pfnCallback, Search_1403AE2C0* pSearch, int nUnused, int nUnused8, int nUnused9);   // 0x00000001403ACFE0

// Finds the item around the unit with the smallest key above nFloor (or else the largest-ranked one at or below it),
// and reports how many were seen.
// 0x00000001403AE2C0
Item_1403AE280* sub_00000001403AE2C0(Owner_1403AE2C0* pOwner, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags,
                                      unsigned int nFloor, unsigned int* pSeen)
{
    Search_1403AE2C0 tSearch;
    tSearch.pBest = nullptr;
    tSearch.nBestKey = 0xFFFFFFFF;
    tSearch.pFallback = nullptr;
    tSearch.nFallbackKey = nFloor;
    tSearch.nFloor = nFloor;
    tSearch.nSeen = 0;

    Item_1403AE280* pResult = nullptr;
    if (pOwner && pUnit)
    {
        sub_00000001403ACFE0(pOwner, pUnit, Area_1403AE2C0(UNITS_GetRoom(pUnit), nX, nY), nRange, nFlags | 0xA783, sub_00000001403AE280, &tSearch, 0, 0, 0);
        pResult = tSearch.pBest ? tSearch.pBest : tSearch.pFallback;
    }
    if (pSeen)
        *pSeen = tSearch.nSeen;
    return pResult;
}
