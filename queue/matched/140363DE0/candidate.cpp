extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct D2GameStrc;
struct Path
{
    unsigned short fractionX, x, fractionY, y;
    char gap8[8];
    int staticX, staticY;
};
struct D2UnitStrc
{
    int dwUnitType;
    char gap4[0x34];
    Path* path;
};
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc *owner, *origin, *target;
    int missileId, x, y, targetX, targetY, gfx, velocity, skill, level, loops;
    char gap48[0x10];
    int attackBonus;
    char gap5C[8];
    int quantityMatched, castId;
    char gap6C[4];
    int initializer, initArg;
    char gap78[0x20];
};
static_assert(sizeof(D2MissileStrc) == 152, "actual descriptor extent");
int sub_0000000140368A20(D2GameStrc*, D2UnitStrc*, int*, int*); // 0x140368A20
struct State_140363700;
int sub_0000000140363700(void*, void*, State_140363700*); // 0x140363700
// iblis: differs actual caller tests EAX>0 and complete matched wrapper tail-forwards the quantity operation result; its legacy void declaration discarded that actual result. Same three real inputs, unchanged opaque body.
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*); // 0x1403AEEA0
inline int X(D2UnitStrc* u)
{
    switch (u->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return u->path->staticX;
    default:
        if (u->path)
            return u->path->x;
        return 0;
    }
}
inline int Y(D2UnitStrc* u)
{
    switch (u->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return u->path->staticY;
    default:
        if (u->path)
            return u->path->y;
        return 0;
    }
}
// Non-original semantic target-initialization boundary over the same source operations, without added calls or accesses.
inline bool SetTarget(D2GameStrc* g, D2UnitStrc* u, D2MissileStrc& p, int x, int y)
{
    if (x && y)
    {
        p.targetX = x;
        p.targetY = y;
        return true;
    }
    return sub_0000000140368A20(g, u, &p.targetX, &p.targetY) != 0;
}
// Complete primary Skills.cpp2329 CreateMissileFromOrigin; exact Throw3B16C0 independently establishes all eleven current slots including context sixth. Actual152B descriptor and modern quantity-state third input retained. No dependency implementation or clobber claim.
// 0x140363DE0
D2UnitStrc* sub_0000000140363DE0(D2GameStrc* g, int missile, D2UnitStrc* u, int skill, int level, int context, int x, int y, int targetX, int targetY, int skipCheck)
{
    D2MissileStrc p;
    memset(&p, 0, sizeof p);
    p.dwFlags = 0x420;
    p.owner = u;
    p.origin = u;
    p.skill = skill;
    p.level = level;
    p.castId = context;
    p.x = (int)((unsigned)x + (unsigned)X(u));
    p.y = (int)((unsigned)y + (unsigned)Y(u));
    p.missileId = missile;
    if (!SetTarget(g, u, p, targetX, targetY))
        return nullptr;
    { if (!(!skipCheck || u->dwUnitType != 0 || sub_0000000140363700(g, u, reinterpret_cast<State_140363700*>(&p)) > 0)) return nullptr; return Create(g, &p); }
}
