struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

// From the verified 0x140362570 unit (the search callback this function passes).
struct Item_140362570
{
    char unk0x00[0x08];
    unsigned int nKey;   // 0x08
};

// Same layout as Search_140362570 in the 0x140362570 unit; the padding is a plain field so /GS adds no cookie.
struct Search_1403625B0
{
    Item_140362570* pBest;      // 0x00
    unsigned int nBestKey;      // 0x08
    unsigned int nPad0C;        // 0x0C
    Item_140362570* pFallback;  // 0x10
    unsigned int nFallbackKey;  // 0x18
    unsigned int nFloor;        // 0x1C
    unsigned int nSeen;         // 0x20
};

struct Context_140362570;
int sub_0000000140362570(Context_140362570* pContext, Item_140362570* pItem);   // 0x0000000140362570

// The area to search: a room and two extents.
struct Area_1403625B0
{
    D2ActiveRoomStrc* pRoom;    // 0x00
    int nX;                     // 0x08
    int nY;                     // 0x0C
    Area_1403625B0(D2ActiveRoomStrc* pRoomIn, int nXIn, int nYIn) : pRoom(pRoomIn), nX(nXIn), nY(nYIn) {}
};

typedef int (*SearchFn_1403625B0)(Context_140362570* pContext, Item_140362570* pItem);
struct Owner_1403625B0;
void sub_00000001403612D0(Owner_1403625B0* pOwner, D2UnitStrc* pUnit, Area_1403625B0 tArea, int nRange, int nFlags,
                          SearchFn_1403625B0 pfnCallback, Search_1403625B0* pSearch, int nUnused, int nUnused8, int nUnused9);   // 0x00000001403612D0

// Finds the item around the unit with the smallest key above nFloor (or else the largest-ranked one at or below it),
// and reports how many were seen.
// 0x00000001403625B0
Item_140362570* sub_00000001403625B0(Owner_1403625B0* pOwner, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags,
                                      unsigned int nFloor, unsigned int* pSeen)
{
    Search_1403625B0 tSearch;
    tSearch.pBest = nullptr;
    tSearch.nBestKey = 0xFFFFFFFF;
    tSearch.pFallback = nullptr;
    tSearch.nFallbackKey = nFloor;
    tSearch.nFloor = nFloor;
    tSearch.nSeen = 0;

    Item_140362570* pResult = nullptr;
    if (pOwner && pUnit)
    {
        sub_00000001403612D0(pOwner, pUnit, Area_1403625B0(UNITS_GetRoom(pUnit), nX, nY), nRange, nFlags | 0xA783, sub_0000000140362570, &tSearch, 0, 0, 0);
        pResult = tSearch.pBest ? tSearch.pBest : tSearch.pFallback;
    }
    if (pSeen)
        *pSeen = tSearch.nSeen;
    return pResult;
}
