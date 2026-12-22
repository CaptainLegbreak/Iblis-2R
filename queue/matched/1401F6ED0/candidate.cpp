struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0

struct CursorState {
    unsigned char reserved[32];
    void* active;
};
struct Object_140167190;
Object_140167190* sub_0000000140167190();   // 0x0000000140167190
struct sub_0000000140226610_Target;
bool sub_00000001401A3C90(sub_0000000140226610_Target* pTarget);   // 0x00000001401A3C90

// 0x1401F6ED0
void sub_00000001401F6ED0()
{
    if (((CursorState*)sub_0000000140167190())->active)
        return;
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
    sub_00000001401A3C90((sub_0000000140226610_Target*)(inventory && inventory->signature == 0x01020304 ? inventory->cursor : nullptr));
}
