// Tries the monster query at four levels and modes in turn (level 0 mode 0, then level 100 with modes 0, 15 and 1)
// and returns true as soon as one succeeds.
struct Game;
struct Unit_14046CAD0;

bool sub_000000014046CE00(Game* game, Unit_14046CAD0* unit, void* value, int query, int, unsigned char level, int mode);   // 0x000000014046CE00

// 0x000000014046CEB0
bool sub_000000014046CEB0(Game* pGame, Unit_14046CAD0* pUnit, void* pValue, int nQuery)
{
    return sub_000000014046CE00(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 0, 0)
        || sub_000000014046CE00(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 100, 0)
        || sub_000000014046CE00(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 100, 15)
        || sub_000000014046CE00(pGame, pUnit, pValue, nQuery, (int)(long long)pGame, 100, 1);
}
