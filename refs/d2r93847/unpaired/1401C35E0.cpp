// 0x00000001401C35E0  Source/D2Client/Unit/Item.cpp
// Adapted from Iblis-Codex ITEM_SetItemMode (1.14d 0x004C1910): sets a client item's mode, freeing or placing its
// collision path for the ground modes, updates its flags (through the D2R unit flag accessors) and, when asked,
// initializes its stat lists and its socket inventory.

struct D2GameStrc;
struct D2UnitStrc
{
    char _unk0x00[0xC];
    unsigned int dwAnimMode;                         // +0x0C
};
struct D2ActiveRoomStrc;
struct D2StatListStrc;

typedef void(*STATLISTCALLBACK)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int);

void UNITS_FreeCollisionPath(D2UnitStrc* pUnit);   // 0x0000000140348B00
void UNITROOM_UpdatePath(D2UnitStrc* pUnit);   // 0x000000014038EEB0
void UNITS_InitializeStaticPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014034D540
void UNITS_BlockCollisionPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403489A0
void UNITROOM_AddUnitToRoom(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x000000014038EBE0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void sub_000000014009B260(D2UnitStrc* pUnit);   // 0x000000014009B260
void sub_00000001401C8130(D2UnitStrc* pItem);   // 0x00000001401C8130
void* sub_00000001401A0780(int nValue, D2UnitStrc* pUnit, int nDelay, int a4, bool a5);   // 0x00000001401A0780
// iblis: differs this caller passes a null unit (rdx) like the 1.14d SOUNDINST_PlaySound
void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034E920(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E920
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0
void STATLIST_AllocStatListEx(D2UnitStrc* pUnit, unsigned char nFlags, STATLISTCALLBACK pfCallback, D2GameStrc* pGame);   // 0x00000001402F65D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
int ITEMS_CheckIfSocketable(D2UnitStrc* pItem);   // 0x0000000140373610
struct D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
void INVENTORY_AllocInventory(D2UnitStrc* pUnit);   // 0x00000001403861C0

// 0x00000001401C35E0
void sub_00000001401C35E0(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bInit)
{
    if (nMode >= 7)
    {
        return;
    }

    if ((pItem->dwAnimMode == 5 || pItem->dwAnimMode == 3) && nMode != 5 && nMode != 3)
    {
        UNITS_FreeCollisionPath(pItem);
    }

    pItem->dwAnimMode = nMode;
    UNITROOM_UpdatePath(pItem);
    switch (pItem->dwAnimMode)
    {
    case 5:
        UNITS_InitializeStaticPath(pItem, pRoom, nX, nY);
        UNITS_BlockCollisionPath(pItem, pRoom, nX, nY);
        UNITROOM_AddUnitToRoom(pItem, pRoom);
        sub_000000014034EE20(pItem, 0);
        sub_000000014009B260(pItem);
        sub_00000001401C8130(pItem);
        break;

    case 3:
        UNITS_InitializeStaticPath(pItem, pRoom, nX, nY);
        UNITS_BlockCollisionPath(pItem, pRoom, nX, nY);
        UNITROOM_AddUnitToRoom(pItem, pRoom);
        sub_000000014034EE20(pItem, 1);
        sub_000000014009B260(pItem);
        break;

    case 4:
        sub_00000001401A0780(0xEB, nullptr, 0, 0, false);
    case 0:
    case 1:
    case 2:
    case 6:
        sub_000000014034EE20(pItem, 0);
        break;

    default:
        return;
    }

    UNITS_SetUnitFlag04(pItem, 0);
    sub_000000014034E5A0(pItem, 0);
    sub_000000014034E920(pItem, 1);
    if (!bInit)
    {
        return;
    }

    ITEMS_SetItemFlag(pItem, 0x10, 1);
    STATLIST_AllocStatListEx(pItem, 0, nullptr, nullptr);
#line 836 "D2Client\\src\\Unit\\Item.cpp"
    D2StatListStrc* pStatList = STATLIST_AllocStatList(0x40, 0, 4, UNITS_GetUnitId(pItem, __FILE__, __LINE__));
    STATLIST_MergeStatLists(pItem, pStatList, 1);
#line 841 "D2Client\\src\\Unit\\Item.cpp"
    if (ITEMS_CheckIfSocketable(pItem) && !UNITS_GetInventory(pItem, __FILE__, __LINE__))
    {
        INVENTORY_AllocInventory(pItem);
    }
}
