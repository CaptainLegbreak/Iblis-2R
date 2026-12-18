// 0x000000014043DEC0  Source/D2Game/Items/Items.cpp
// Based on Iblis-Codex ITEMS_FreeSocketInventoryAndTimers (Source/D2Game/ITEMS/Items.cpp): a socketable item gives up
// its socketed items and frees its inventory (D2R clears the pointer first), then its timers go.
struct D2GameStrc;
struct D2InventoryStrc;

struct D2UnitStrc
{
    char _unk0x00[0x90];
    D2InventoryStrc* pInventory;                     // +0x90
};

int ITEMS_CheckIfSocketable(D2UnitStrc* pItem);   // 0x0000000140373610
void sub_000000014048FA40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FA40
void sub_0000000140388090(D2InventoryStrc* pInventory);   // 0x0000000140388090
void sub_000000014048BC80(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048BC80

// 0x000000014043DEC0
void ITEMS_FreeSocketInventoryAndTimers(D2GameStrc* pGame, D2UnitStrc* pItem)
{
    if (ITEMS_CheckIfSocketable(pItem))
    {
        sub_000000014048FA40(pGame, pItem);
        D2InventoryStrc* pInventory = pItem->pInventory;
        pItem->pInventory = nullptr;
        if (pInventory)
        {
            sub_0000000140388090(pInventory);
        }
    }

    sub_000000014048BC80(pGame, pItem);
}
