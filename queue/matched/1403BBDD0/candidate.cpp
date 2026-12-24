struct Game;
struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct MonsterRecord {
    unsigned char reserved[137];
    unsigned char field_89;
};
struct TargetSearch {
    Unit* nearest;
    Unit* fallback;
    unsigned char reserved[8];
    int distance;
    int fallbackDistance;
    unsigned char padding[8];
    Unit* excluded;
};
int sub_00000001403BB920(Game*, Unit*, Unit*); // 0x1403BB920
int sub_00000001403BACE0(Unit*, Unit*); // 0x1403BACE0
MonsterRecord* sub_00000001400670E0(unsigned char, int); // 0x1400670E0
int sub_000000014023BF10(Unit*, Unit*, int); // 0x14023BF10

// 0x1403BBDD0
Unit* sub_00000001403BBDD0(Game* game, Unit* origin, Unit* unit, TargetSearch* search)
{
    if (!sub_00000001403BB920(game, origin, unit))
        return nullptr;
    int distance = sub_00000001403BACE0(unit, origin);
    if (distance > 48)
        return nullptr;
    int rating;
    if (!unit) {
        rating = 0;
    } else {
        switch (unit->type) {
        case 0:
            rating = 14;
            break;
        case 1: {
            MonsterRecord* record = sub_00000001400670E0(unit->tableIndex, unit->classId);
            if (!record)
                rating = 0;
            else
                rating = record->field_89;
            break;
        }
        default:
            rating = 0;
        }
    }
    if ((rating > 1 && distance < search->distance) ||
        (rating <= 1 && distance < search->fallbackDistance)) {
        if (!sub_000000014023BF10(unit, origin, 4)) {
            if (rating > 1) {
                search->nearest = unit;
                search->distance = distance;
            } else {
                search->fallback = unit;
                search->fallbackDistance = distance;
            }
        }
    }
    return nullptr;
}
