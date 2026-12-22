extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a check that can never hold and leaves no code. It only makes the pointer count as used once more, which decides its register.
template<class T> __forceinline void UseAgain_140413FB0(T* p) { void* pNone; if (p) pNone = nullptr; else pNone = (void*)p; if (pNone) _ReadWriteBarrier(); }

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
    if (unit->secondaryFlags & 0x4000000)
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

// The parameter is a small class of its own: that decides which register it is kept in.
struct Game_140413FB0
{
    Game* game;
    Game_140413FB0(Game* gameIn) : game(gameIn) {}
};

// 0x140413FB0
int sub_0000000140413FB0(Game_140413FB0 tGame, Unit* origin, Unit* unit, void* context)
{
    UseAgain_140413FB0(origin);
    if (!unit || !IsTarget_140413FB0(unit) || (unit->flags & 0x10000) || IsDead_140413FB0(unit) || !(unit->flags & 4))
        return 0;
    return sub_0000000140379B10(tGame.game, origin, unit, true);
}
