// Takes an equipped item off a unit's body location: either moves it into the player's inventory (finding a place,
// then telling the server and playing its sound), or swaps it with the item on the cursor.
struct Unit
{
    int type;                               // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
};
struct D2UnitStrc;

struct Grid
{
    unsigned char nWidth;                   // 0x00
    unsigned char nHeight;                  // 0x01
    char aUnk02[0x16];                      // 0x02
    Unit** slots;                           // 0x18
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char pad04[0x40 - 0x04];
    Unit* pCursorItem;                      // 0x40
};
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x000000014023E110

struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs takes the generic unit type used here
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
int sub_000000014023F460(void* pInventory, Unit* pItem, int nRecord, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
void sub_0000000140149590(char nType, int nMode, int nTargetId, int nSourceId, int nArg5, int nArg6, int nArg7);   // 0x0000000140149590
void sub_0000000140120D50(unsigned char nMessage, int nCursorItemId, int nUnitId, int nItemId, int nBodyLoc);   // 0x0000000140120D50
int sub_00000001400AC000(Unit* pUnit);   // 0x00000001400AC000
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_00000001400AE530(D2UnitStrc* pUnit);   // 0x00000001400AE530
char* sub_00000001400BD800();   // 0x00000001400BD800
struct ObjectDesc_1400C0520;
struct ObjectOwner_1400C0520;
bool sub_00000001400C0520(const ObjectDesc_1400C0520* pDesc, void* pUnused, ObjectOwner_1400C0520* pOwner);   // 0x00000001400C0520

struct Position_14013BB60
{
    int nX;
    int nY;
};

inline Unit* GetBodyItem(Inventory* pInventory, int nBodyLoc)
{
    if (!pInventory || pInventory->signature != 0x01020304)
        return nullptr;
    if (nBodyLoc < 0 || nBodyLoc >= 13)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->slots[nBodyLoc];
}

inline Unit* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->pCursorItem;
    return nullptr;
}

inline int GetUnitId(Unit* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->nId;
    return nId;
}

// 0x000000014013BB60
void sub_000000014013BB60(Unit* pUnit, int nBodyLoc, bool bToInventory)
{
    auto& pUnitRef = pUnit;   // non-original: the parameter through a reference decides its register
    auto& nBodyLocRef = nBodyLoc;   // non-original: the parameter through a reference decides its register
    auto& bToInventoryRef = bToInventory;   // non-original: the parameter through a reference decides its register
    Unit* pItem = GetBodyItem((Inventory*)sub_0000000140236970(pUnitRef), nBodyLocRef);
    if (!pItem)
        return;

    if (bToInventoryRef)
    {
        Position_14013BB60 tPos = {};
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        void* pInventory = sub_0000000140236970(pPlayer);
        const int nRecord = sub_00000001402385C0((D2UnitStrc*)pPlayer, 0, g_0000000141D22448 ? g_0000000141D22448->n5C != 1 : 1);
        if (!sub_000000014023F460(pInventory, pItem, nRecord, &tPos.nX, &tPos.nY, 0))
        {
            sub_00000001400F0180(3, 0, 0, 0, false);
            return;
        }
        sub_0000000140149590(0x5B, -1, GetUnitId(pUnitRef), pItem->nId, nBodyLocRef, 0, ((unsigned short)tPos.nY << 16) | (unsigned short)tPos.nX);
        sub_00000001400F0180(sub_00000001400AC000(pItem), 0, 0, 0, false);
        char* pState = sub_00000001400BD800();
        if (g_0000000141DCF25F)
            sub_00000001400C0520((const ObjectDesc_1400C0520*)(pState + 0x13F4), nullptr, (ObjectOwner_1400C0520*)(pState + 0xDF40));
    }
    else
    {
        Unit* pCursorItem = INVENTORY_GetCursorItem((Inventory*)sub_0000000140236970(sub_000000014006B290(g_PlayerIndex)));
        sub_0000000140120D50(0x51, GetUnitId(pCursorItem), GetUnitId(pUnitRef), pItem->nId, nBodyLocRef);
        sub_00000001400AE530((D2UnitStrc*)pItem);
    }
}
