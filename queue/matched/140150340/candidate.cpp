struct Unit;
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void* sub_000000014028FAC0(Unit*, int, int); // 0x14028FAC0
struct Game_140291B00;
struct Entry_140291B00;
bool sub_0000000140291B00(Game_140291B00* pGame, Entry_140291B00* pEntry);   // 0x0000000140291B00

// 0x140150340
int sub_0000000140150340(int id, int ownerId)
{
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    if (!player)
        return 0;
    void* entry = sub_000000014028FAC0(player, id, ownerId);
    if (!entry || !sub_0000000140291B00((Game_140291B00*)player, (Entry_140291B00*)entry))
        return 0;
    return 1;
}
