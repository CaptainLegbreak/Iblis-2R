// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void sub_000000014023FEC0(Inventory*, Unit*); // 0x14023FEC0
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380
void sub_00000001400A7280(Unit*); // 0x1400A7280

static __forceinline Unit* cursorItem(Inventory* inv)
{
    if (!inv) return nullptr;
    if (inv->signature != 0x01020304) return nullptr;
    return inv->cursor;
}

// 0x14013F110
void sub_000000014013F110(Inventory* inventory, Unit* item)
{
    if (item) {
        sub_000000014023FEC0(inventory, item);
        sub_0000000140133D30((void*)(cursorItem(inventory)));
        UNITS_ChangeAnimMode(item, 4);
    }
    sub_00000001400A7280(sub_000000014006B290(g_PlayerIndex));
}
