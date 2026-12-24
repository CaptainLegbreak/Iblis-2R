struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* GetPlayerData(Unit*); // 0x140236970

struct CursorState {
    unsigned char reserved[32];
    void* active;
};
struct Object_140138CB0;
Object_140138CB0* sub_0000000140138CB0();   // 0x0000000140138CB0
struct sub_0000000140226610_Target;
bool sub_0000000140166540(sub_0000000140226610_Target* pTarget);   // 0x0000000140166540

// 0x1401B43A0
void sub_00000001401B43A0()
{
    if (((CursorState*)sub_0000000140138CB0())->active)
        return;
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
    sub_0000000140166540((sub_0000000140226610_Target*)(inventory && inventory->signature == 0x01020304 ? inventory->cursor : nullptr));
}
