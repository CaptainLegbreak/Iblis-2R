// Trade (D2Client): refreshes the trading partner's unit and the cursor item, then reports the trade state change.
struct Inventory;
struct ItemLink { Inventory* inventory; };
struct ItemData { unsigned char reserved[160]; ItemLink link; };
struct Unit { int type; unsigned char reserved[8]; int nModeC; ItemData* data; };
struct Inventory { unsigned int signature; unsigned char reserved[60]; Unit* cursor; };

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_0000000140194770(Unit* pUnit);   // 0x0000000140194770
void sub_0000000140194610(Unit* pUnit);   // 0x0000000140194610
Inventory* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
void sub_0000000140284D40(Unit*); // 0x0000000140284D40
void sub_000000014015F290(Unit*); // 0x000000014015F290
void sub_00000001400BE470(Unit*); // 0x00000001400BE470
void sub_00000001400F8DE0(void* pTable, unsigned long long nKey, void* pValue);   // 0x00000001400F8DE0

extern int g_0000000141E14948;   // 0x0000000141E14948
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern char g_0000000141EDB08A;   // 0x0000000141EDB08A

// non-original: named inline cursor accessor keeps the two null-return guards explicit.
static __forceinline Unit* GetCursor_140194A00(Inventory* pInventory) { if (!pInventory) return nullptr; if (pInventory->signature!=0x01020304) return nullptr; return pInventory->cursor; }

// 0x0000000140194A00
void sub_0000000140194A00()
{
    if (g_0000000141E14948 == -1)
        return;
    Unit* pUnit = sub_000000014006DD30(g_0000000141E14948, 0);
    sub_0000000140194770(pUnit);
    sub_0000000140194610(pUnit);
    Inventory* pInventory = GetPlayerData(pUnit);
    if (pInventory && pInventory->signature == 0x01020304)
    {
        Unit* pItem = pInventory->cursor;
        if (pItem && pItem->type == 4 && pItem->data)
        {
            ItemLink* pLink = &pItem->data->link;
            if (pLink)
                sub_0000000140284D40(pItem);
        }
    }
    sub_000000014015F290(GetCursor_140194A00(pInventory));
    sub_00000001400BE470(pUnit);
    sub_00000001400F8DE0(g_0000000141EF6918, 0xF2D7CF8E9CC08212ull, &g_0000000141EDB08A);
}
