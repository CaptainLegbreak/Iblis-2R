// Client player free. Shape from Iblis-Codex's PLAYER_FreeClientPlayer (Player.cpp); D2R first hands the
// player's corpse links back (state 186) and drops each node of its inventory list, then frees as classic does.
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2InventoryNodeStrc;
struct D2DynamicPathStrc;
struct D2DrlgActStrc;

struct D2PlayerUnitStrc
{
    char _unk0x00[0x38];
    D2DynamicPathStrc* pDynamicPath;                 // +0x38
    char _unk0x40[0x50];
    D2InventoryStrc* pInventory;                     // +0x90
};

void sub_0000000140102F10(D2UnitStrc* pUnit);   // 0x0000000140102F10
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int sub_0000000140388BA0(D2InventoryStrc* pInventory);   // 0x0000000140388BA0
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_0000000140389910(D2InventoryStrc* pInventory, int nUnitId);   // 0x0000000140389910
D2InventoryNodeStrc* sub_0000000140388E00_GetFirstNode(D2InventoryStrc* pInventory);   // 0x0000000140388E00
int PATH_GetPrecisionX(const D2InventoryNodeStrc* pNode);   // 0x00000001402EF880
// iblis: differs identical-code-folded getter of the int at +0x8, used here on an inventory node
void sub_0000000140153010(D2UnitStrc* pUnit);   // 0x0000000140153010
void sub_0000000140343210(D2UnitStrc* pUnit);   // 0x0000000140343210
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_0000000140342BB0(D2DynamicPathStrc* pPath);   // 0x0000000140342BB0
void UNITS_SetDynamicPath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath);   // 0x000000014034EAE0
void sub_0000000140099C40(D2UnitStrc* pUnit, int nArg);   // 0x0000000140099C40
void sub_0000000140388090(D2InventoryStrc* pInventory);   // 0x0000000140388090
void* sub_000000014033EE70(D2UnitStrc* pUnit, int a2);   // 0x000000014033EE70
void sub_00000001400E33F0(void* pLight);   // 0x00000001400E33F0
void sub_0000000140099E80(D2UnitStrc* pUnit);   // 0x0000000140099E80
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_000000014009B360(D2UnitStrc* pUnit, int a2);   // 0x000000014009B360
void sub_0000000140349320(D2UnitStrc* pUnit);   // 0x0000000140349320
void sub_0000000140102E20(D2UnitStrc* pUnit);   // 0x0000000140102E20

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

// 0x00000001400FEBC0
void PLAYER_FreeClientPlayer(D2UnitStrc* pUnit)
{
    sub_0000000140102F10(pUnit);

    if (STATES_CheckState(pUnit, 186))
    {
        D2UnitStrc* pOwner = sub_000000014009A5D0_FindUnit(sub_0000000140388BA0(UNITS_GetInventory(pUnit, "D2Client\\src\\Unit\\Player.cpp", 402)), 0);
        if (pOwner)
        {
            const int nUnitId = UNITS_GetUnitId(pUnit, "D2Client\\src\\Unit\\Player.cpp", 405);
            D2InventoryStrc* pOwnerInventory = UNITS_GetInventory(pOwner, "D2Client\\src\\Unit\\Player.cpp", 405);
            sub_0000000140389910(pOwnerInventory, nUnitId);
        }
    }

    D2InventoryNodeStrc* pNode;
    while ((pNode = sub_0000000140388E00_GetFirstNode(UNITS_GetInventory(pUnit, "D2Client\\src\\Unit\\Player.cpp", 409))) != nullptr)
    {
        const int nUnitId = PATH_GetPrecisionX(pNode);
        D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, "D2Client\\src\\Unit\\Player.cpp", 411);
        sub_0000000140389910(pInventory, nUnitId);
    }

    sub_0000000140153010(pUnit);
    if (gpGlobal_007A0634)
    {
        sub_0000000140343210(pUnit);
        UNITROOM_RemoveUnitFromRoom(pUnit);
    }

    D2PlayerUnitStrc* pPlayer = (D2PlayerUnitStrc*)pUnit;
    sub_0000000140342BB0(pPlayer->pDynamicPath);
    UNITS_SetDynamicPath(pUnit, nullptr);
    sub_0000000140099C40(pUnit, 0);

    D2InventoryStrc* pInventory = pPlayer->pInventory;
    pPlayer->pInventory = nullptr;
    if (pInventory)
    {
        sub_0000000140388090(pInventory);
    }

    void* pRoomLight = sub_000000014033EE70(pUnit, 0);
    if (pRoomLight)
    {
        sub_00000001400E33F0(pRoomLight);
    }

    sub_0000000140099E80(pUnit);
    if (pUnit == sub_000000014009A480(sub_000000014008B2D0()))
    {
        sub_000000014009B360(nullptr, 0);
    }
    sub_0000000140349320(pUnit);
    sub_0000000140102E20(pUnit);
}
