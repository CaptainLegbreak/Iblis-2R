struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* GetPlayerData(Unit*); // 0x140236970

extern int g_0000000141DEBE64; // 0x141DEBE64
extern int g_0000000141DEBE60; // 0x141DEBE60
extern int g_0000000141DEBCEC; // 0x141DEBCEC
extern int g_0000000141DEBC34; // 0x141DEBC34
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void sub_000000014014DB10(int); // 0x14014DB10
void sub_00000001400909B0(int, int); // 0x1400909B0
void sub_00000001401652E0(); // 0x1401652E0

// 0x1401655A0
void sub_00000001401655A0()
{
    if (g_0000000141DEBE64 == 3)
        return;
    if (g_0000000141DEBE64 == 2) {
        Unit* player = sub_000000014006B290(g_PlayerIndex);
        Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
        sub_0000000140133D30((void*)(inventory && inventory->signature == 0x01020304 ? inventory->cursor : nullptr));
    }
    if (g_0000000141DEBE60) {
        g_0000000141DEBC34 = 0;
        sub_000000014014DB10(g_0000000141DEBCEC);
        sub_00000001400909B0(8, 0);
    }
    sub_00000001401652E0();
}
