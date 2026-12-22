struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0

extern int g_0000000141EDB0CC; // 0x141EDB0CC
extern int g_0000000141EDB0C8; // 0x141EDB0C8
extern int g_0000000141EDAF5C; // 0x141EDAF5C
extern int g_0000000141EDAEA4; // 0x141EDAEA4
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void sub_000000014017FEB0(int); // 0x14017FEB0
void sub_00000001400A1070(int, int); // 0x1400A1070
void sub_00000001401A2970(); // 0x1401A2970

// 0x1401A2C30
void sub_00000001401A2C30()
{
    if (g_0000000141EDB0CC == 3)
        return;
    if (g_0000000141EDB0CC == 2) {
        Unit* player = sub_0000000140073B10(g_PlayerIndex);
        Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
        sub_000000014015F290((void*)(inventory && inventory->signature == 0x01020304 ? inventory->cursor : nullptr));
    }
    if (g_0000000141EDB0C8) {
        g_0000000141EDAEA4 = 0;
        sub_000000014017FEB0(g_0000000141EDAF5C);
        sub_00000001400A1070(8, 0);
    }
    sub_00000001401A2970();
}
