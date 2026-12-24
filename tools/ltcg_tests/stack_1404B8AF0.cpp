// Tries the monster query at four levels and modes in turn (level 0 mode 0, then level 100 with modes 0, 15 and 1)
// and returns true as soon as one succeeds.
struct Game;
struct Unit_1404B8710;

bool sub_00000001404B8A40(Game* game, Unit_1404B8710* unit, void* value, int query, int, unsigned char level, int mode);   // 0x00000001404B8A40

// 0x00000001404B8AF0
bool sub_00000001404B8AF0(Game* pGame, Unit_1404B8710* pUnit, void* pValue, int nQuery)
{
    return sub_00000001404B8A40(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 0, 0)
        || sub_00000001404B8A40(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 100, 0)
        || sub_00000001404B8A40(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 100, 15)
        || sub_00000001404B8A40(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 100, 1);
}
