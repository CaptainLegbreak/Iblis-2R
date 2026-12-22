// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void sub_0000000140286E80(Inventory*, Unit*); // 0x140286E80
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320
void sub_00000001400BE470(Unit*); // 0x1400BE470

static __forceinline Unit* cursorItem(Inventory* inv)
{
    if (!inv) return nullptr;
    if (inv->signature != 0x01020304) return nullptr;
    return inv->cursor;
}

// 0x14016D370
void sub_000000014016D370(Inventory* inventory, Unit* item)
{
    if (item) {
        sub_0000000140286E80(inventory, item);
        sub_000000014015F290((void*)(cursorItem(inventory)));
        UNITS_ChangeAnimMode(item, 4);
    }
    sub_00000001400BE470(sub_0000000140073B10(g_PlayerIndex));
}
