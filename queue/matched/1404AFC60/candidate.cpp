struct Game;
struct Unit;
int sub_00000001404130C0(Unit*, Unit*); // 0x1404130C0
struct AdjacentSearch {
    Unit* origin;
    Unit* found;
    int count;
};

// 0x1404AFC60
void sub_00000001404AFC60(Game*, Unit*, Unit* unit, AdjacentSearch* search)
{
    if (search->origin != unit && sub_00000001404130C0(search->origin, unit) <= 1) {
        ++search->count;
        search->found = unit;
    }
}
