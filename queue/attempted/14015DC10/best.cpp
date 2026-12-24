// Trade (D2Client): refreshes the trading partner's unit and the cursor item, then reports the trade state change.
struct Inventory;
struct ItemLink { Inventory* inventory; };
struct ItemData { unsigned char reserved[160]; ItemLink link; };
struct Unit { int type; unsigned char reserved[8]; int nModeC; ItemData* data; };
struct Inventory { unsigned int signature; unsigned char reserved[60]; Unit* cursor; };

Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_000000014015D960(Unit* pUnit);   // 0x000000014015D960
void sub_000000014015D7E0(Unit* pUnit);   // 0x000000014015D7E0
Inventory* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
void sub_000000014023DD50(Unit*); // 0x000000014023DD50
void sub_0000000140133D30(Unit*); // 0x0000000140133D30
void sub_00000001400A7280(Unit*); // 0x00000001400A7280
void sub_00000001400DCEF0(void* pTable, unsigned long long nKey, void* pValue);   // 0x00000001400DCEF0

extern int g_0000000141D256C8;   // 0x0000000141D256C8
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern char g_0000000141DEBE22;   // 0x0000000141DEBE22

// non-original: named inline cursor accessor keeps the two null-return guards explicit.
static __forceinline Unit* GetCursor_14015DC10(Inventory* pInventory) { if (!pInventory) return nullptr; if (pInventory->signature!=0x01020304) return nullptr; return pInventory->cursor; }

// 0x000000014015DC10
void sub_000000014015DC10()
{
    if (g_0000000141D256C8 == -1)
        return;
    Unit* pUnit = sub_0000000140067470(g_0000000141D256C8, 0);
    sub_000000014015D960(pUnit);
    sub_000000014015D7E0(pUnit);
    Inventory* pInventory = GetPlayerData(pUnit);
    if (pInventory && pInventory->signature == 0x01020304)
    {
        Unit* pItem = pInventory->cursor;
        if (pItem && pItem->type == 4 && pItem->data)
        {
            ItemLink* pLink = &pItem->data->link;
            if (pLink)
                sub_000000014023DD50(pItem);
        }
    }
    sub_0000000140133D30(GetCursor_14015DC10(pInventory));
    sub_00000001400A7280(pUnit);
    sub_00000001400DCEF0(g_0000000141E076B0, 0xF2D7CF8E9CC08212ull, &g_0000000141DEBE22);
}
