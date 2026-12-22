struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0

struct sub_0000000140226610_Target;
bool sub_00000001401A3C90(sub_0000000140226610_Target* pTarget);   // 0x00000001401A3C90

// 0x1401F6C20
bool sub_00000001401F6C20()
{
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    Unit* item;
    if (!player) {
        item = nullptr;
    } else {
        Inventory* inventory = static_cast<Inventory*>(GetPlayerData(player));
        if (!inventory || inventory->signature != 0x01020304)
            item = nullptr;
        else
            item = inventory->cursor;
    }
    return sub_00000001401A3C90((sub_0000000140226610_Target*)item);
}
