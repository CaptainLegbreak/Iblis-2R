struct Game;
struct Unit;
int sub_00000001403BACE0(Unit*, Unit*); // 0x1403BACE0
struct AdjacentSearch {
    Unit* origin;
    Unit* found;
    int count;
};

// 0x140464380
void sub_0000000140464380(Game*, Unit*, Unit* unit, AdjacentSearch* search)
{
    if (search->origin != unit && sub_00000001403BACE0(search->origin, unit) <= 1) {
        ++search->count;
        search->found = unit;
    }
}
