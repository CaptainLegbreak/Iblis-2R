extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a check that can never hold and leaves no code. It only makes the pointer count as used once more, which decides its register.
template<class T> __forceinline void UseAgain_1403BBB80(T* p) { void* pNone; if (p) pNone = nullptr; else pNone = (void*)p; if (pNone) _ReadWriteBarrier(); }

struct Game;
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
    unsigned char reserved[276];
    unsigned int flags;
    unsigned int secondaryFlags;
};
int sub_000000014032E420(Game*, Unit*, Unit*, bool); // 0x14032E420

// Player modes 0 and 17 and monster modes 0 and 12 are death and dead; other units are dead by their flag.
inline bool IsDead_1403BBB80(Unit* unit)
{
    switch (unit->type)
    {
    case 0:
        return !unit->mode || unit->mode == 17;
    case 1:
        return !unit->mode || unit->mode == 12;
    }
    if (unit->secondaryFlags & 0x4000000)
        return true;
    return false;
}

inline bool IsTarget_1403BBB80(Unit* unit)
{
    switch (unit->type)
    {
    case 0:
    case 1:
        return true;
    }
    return false;
}

// The parameter is a small class of its own: that decides which register it is kept in.
struct Game_1403BBB80
{
    Game* game;
    Game_1403BBB80(Game* gameIn) : game(gameIn) {}
};

// 0x1403BBB80
int sub_00000001403BBB80(Game_1403BBB80 tGame, Unit* origin, Unit* unit, void* context)
{
    UseAgain_1403BBB80(origin);
    if (!unit || !IsTarget_1403BBB80(unit) || (unit->flags & 0x10000) || IsDead_1403BBB80(unit) || !(unit->flags & 4))
        return 0;
    return sub_000000014032E420(tGame.game, origin, unit, true);
}
