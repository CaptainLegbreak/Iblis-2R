struct Game;
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
    unsigned char reserved[276];
    unsigned int flags;
    unsigned int flagsEx;
};
int sub_0000000140379B10(Game*, Unit*, Unit*, bool); // 0x140379B10

// Player modes 0 and 17 and monster modes 0 and 12 are death and dead; other units are dead by their flag.
inline bool IsDead_140413FB0(Unit* unit)
{
    switch (unit->type)
    {
    case 0:
        return !unit->mode || unit->mode == 17;
    case 1:
        return !unit->mode || unit->mode == 12;
    }
    if (unit->flagsEx & 0x4000000)
        return true;
    return false;
}

inline bool IsTarget_140413FB0(Unit* unit)
{
    switch (unit->type)
    {
    case 0:
    case 1:
        return true;
    }
    return false;
}

// 0x140413FB0
int sub_0000000140413FB0(Game* game, Unit* origin, Unit* unit, void* context)
{
    if (!unit || !IsTarget_140413FB0(unit) || (unit->flags & 0x10000) || IsDead_140413FB0(unit) || !(unit->flags & 4))
        return 0;
    return sub_0000000140379B10(game, origin, unit, true);
}
