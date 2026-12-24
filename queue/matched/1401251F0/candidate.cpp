struct Unit;
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* sub_0000000140248AB0(Unit*, int, int); // 0x140248AB0
struct Game_14024AAB0;
struct Entry_14024AAB0;
bool sub_000000014024AAB0(Game_14024AAB0* pGame, Entry_14024AAB0* pEntry);   // 0x000000014024AAB0

// 0x1401251F0
int sub_00000001401251F0(int id, int ownerId)
{
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    if (!player)
        return 0;
    void* entry = sub_0000000140248AB0(player, id, ownerId);
    if (!entry || !sub_000000014024AAB0((Game_14024AAB0*)player, (Entry_14024AAB0*)entry))
        return 0;
    return 1;
}
