// 0x0000000140416380  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): applies 0x14040AFE0 (with the same arguments) to the player's followers (the
// inventory's follower nodes, +0x68 / +0x10), all of them or only the n-th when the argument is a positive number,
// stopping at a follower in state 0xD1. Without a positive number it first runs the itemgroundclear cheat with "4".
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2InventoryStrc;
struct D2InventoryNodeStrc;
struct D2DynamicPathStrc;

typedef unsigned long long Size;

struct LootFilterString;

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct LootFilterString
{
    char* pData;                                     // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x100];                             // +0x18

    LootFilterString()
    {
        pData = aBuffer;
        nLength = 0;
        nCapacity = 0x80000000000000FF;
        pData[0] = '\0';
        sub_0000000140076210_Reserve(this, 0);
        pData[0] = '\0';
        nLength = 0;
    }

    ~LootFilterString()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pBlock = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pBlock);
        }
    }

    void Format(const char* szFormat, ...);   // 0x00000001400CE510
};

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int PLRMSGCHEATS_CheatItemgroundclear(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x0000000140410CC0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2InventoryNodeStrc* sub_0000000140388E00_GetFirstNode(D2InventoryStrc* pInventory);   // 0x0000000140388E00
D2InventoryNodeStrc* sub_000000014038CD70_GetNextNode(D2InventoryNodeStrc* pNode);   // 0x000000014038CD70
// The image folds identical getters: a node's unit id is read by PATH_GetPrecisionX's body.
int PATH_GetPrecisionX(const D2DynamicPathStrc* pPath); // 0x00000001402EF880
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void sub_000000014040AFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, const char* szArgs);   // 0x000000014040AFE0

// 0x0000000140416380
int sub_0000000140416380(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nIndex = szArgs ? sub_00000001412DA3A4(szArgs) : -1;

    if (nIndex <= 0)
    {
        LootFilterString tArgs;
        tArgs.Format("%d", 4);
        PLRMSGCHEATS_CheatItemgroundclear(pGame, pPlayer, tArgs.pData);
    }

#line 6332 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, __FILE__, __LINE__);
    int nCount = 0;
    for (D2InventoryNodeStrc* pNode = sub_0000000140388E00_GetFirstNode(pInventory); pNode; pNode = sub_000000014038CD70_GetNextNode(pNode))
    {
        ++nCount;
        if (nIndex == nCount || nIndex < 0)
        {
            D2UnitStrc* pFollower = SUNIT_GetServerUnit(pGame, 0, PATH_GetPrecisionX(reinterpret_cast<const D2DynamicPathStrc*>(pNode)));
            if (STATES_CheckState(pFollower, 0xD1))
            {
                break;
            }

            sub_000000014040AFE0(pGame, pFollower, szArgs);
        }
    }

    return 1;
}
