struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0

struct Widget;
struct Panel {
    unsigned char reserved[1088];
    Widget* widget;
};
extern int g_0000000141EDB0CC; // 0x141EDB0CC
extern int g_0000000141EDB0D4; // 0x141EDB0D4
Panel* sub_000000014018B0C0(); // 0x14018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
Unit* sub_000000014006DD30(int, int); // 0x14006DD30

// 0x1401F3D10
void sub_00000001401F3D10()
{
    Panel* panel = sub_000000014018B0C0();
    if (!panel)
        return;
    Widget* widget = panel->widget;
    if (!widget)
        return;
    sub_0000000140670F90((Handler_140670F90*)widget, 0);
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
    if (inventory && inventory->signature == 0x01020304 && inventory->cursor) {
        if (g_0000000141EDB0CC != 2 || !sub_000000014006DD30(g_0000000141EDB0D4, 4))
            return;
    }
    sub_0000000140670F90((Handler_140670F90*)widget, 1);
}
