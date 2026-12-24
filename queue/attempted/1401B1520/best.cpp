struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* GetPlayerData(Unit*); // 0x140236970

struct Widget;
struct Panel {
    unsigned char reserved[1088];
    Widget* widget;
};
extern int g_0000000141DEBE64; // 0x141DEBE64
extern int g_0000000141DEBE6C; // 0x141DEBE6C
Panel* sub_0000000140156960(); // 0x140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
Unit* sub_0000000140067470(int, int); // 0x140067470

// 0x1401B1520
void sub_00000001401B1520()
{
    Panel* panel = sub_0000000140156960();
    if (!panel)
        return;
    Widget* widget = panel->widget;
    if (!widget)
        return;
    sub_00000001406016E0((Handler_1406016E0*)widget, 0);
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
    if (inventory && inventory->signature == 0x01020304 && inventory->cursor) {
        if (g_0000000141DEBE64 != 2 || !sub_0000000140067470(g_0000000141DEBE6C, 4))
            return;
    }
    sub_00000001406016E0((Handler_1406016E0*)widget, 1);
}
